#include "OpenGLShader.hpp"
#include "Cacao/Core/Exceptions.hpp"
#include "Cacao/Graphics/GPU.hpp"
#include "../OpenGLModule.hpp"
#include "Graphics-Private/CommandBufferCast.hpp"
#include "Graphics-Private/Targetgen.hpp"

#include "glad/gl.h"

namespace Cacao {
	void OpenGLShaderImpl::Bake(bool& success) {
		//Convert Slang IR to GLSL
		libcacaoasset::Shader shdr = {};
		shdr.irCode = irBuffer;
		shdr.descriptor = descriptor;
		GLSL code = GenerateGLSL(shdr, false);
		vertexGLSL = code.vertex;
		fragmentGLSL = code.fragment;

		//Open-GL specific stuff needs to be on the GPU thread
		std::unique_ptr<OpenGLCommandBuffer> cmd = CBCast<OpenGLCommandBuffer>(CommandBuffer::Create());
		cmd->AddTask([this, &success]() {
			//Compile vertex stage
			GLuint vertexStage = glCreateShader(GL_VERTEX_SHADER);
			const GLchar* vsrc = vertexGLSL.c_str();
			glShaderSource(vertexStage, 1, &vsrc, 0);
			glCompileShader(vertexStage);

			//Check success
			GLint status;
			glGetShaderiv(vertexStage, GL_COMPILE_STATUS, &status);
			if(status == GL_FALSE) {
				//Obtain error
				GLint len = 0;
				glGetShaderiv(vertexStage, GL_INFO_LOG_LENGTH, &len);
				std::string log;
				log.resize(len);
				glGetShaderInfoLog(vertexStage, len, &len, log.data());

				//Clean up resources
				glDeleteShader(vertexStage);

				//Throw error
				Check<ExternalException>(false, std::format("Failed to compile shader vertex stage: {}", log));
			}

			//Compile fragment stage
			GLuint fragmentStage = glCreateShader(GL_FRAGMENT_SHADER);
			const GLchar* fsrc = fragmentGLSL.c_str();
			glShaderSource(fragmentStage, 1, &fsrc, 0);
			glCompileShader(fragmentStage);

			//Check success
			glGetShaderiv(fragmentStage, GL_COMPILE_STATUS, &status);
			if(status == GL_FALSE) {
				//Obtain error
				GLint len = 0;
				glGetShaderiv(fragmentStage, GL_INFO_LOG_LENGTH, &len);
				std::string log;
				log.resize(len);
				glGetShaderInfoLog(fragmentStage, len, &len, log.data());

				//Clean up resources
				glDeleteShader(fragmentStage);
				glDeleteShader(vertexStage);

				//Throw error
				Check<ExternalException>(false, std::format("Failed to compile shader fragment stage: {}", log));
			}

			//Build shader program
			program = glCreateProgram();
			glAttachShader(program, vertexStage);
			glAttachShader(program, fragmentStage);
			glLinkProgram(program);

			//Check success
			glGetProgramiv(program, GL_LINK_STATUS, &status);
			if(status == GL_FALSE) {
				//Obtain error
				GLint len = 0;
				glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
				std::string log;
				log.resize(len);
				glGetProgramInfoLog(program, len, &len, log.data());

				//Clean up resources
				glDeleteProgram(program);
				glDeleteShader(fragmentStage);
				glDeleteShader(vertexStage);

				//Throw error
				Check<ExternalException>(false, std::format("Failed to link shader program: {}", log));
			}

			//Free shader stages (no longer needed)
			glDetachShader(program, vertexStage);
			glDetachShader(program, fragmentStage);
			glDeleteShader(vertexStage);
			glDeleteShader(fragmentStage);

			//Bind globals UBO to program
			GLuint globalDataIndex = glGetUniformBlockIndex(program, "Cacao_GlobalData_std140");
			Check<ExternalException>(globalDataIndex != GL_INVALID_INDEX, "Failed to locate engine globals data uniform block!");
			glUniformBlockBinding(program, globalDataIndex, 0);

			//Create and bind material data uniform
			if(descriptor.uniformParams.size() > 0) {
				//Create buffer
				glGenBuffers(1, &ubo);

				//Size it appropriately
				std::size_t sizeTracker = 0;
				for(const libcacaoasset::Shader::Descriptor::UniformParameter& uparam : descriptor.uniformParams) {
					//Determine how large the parameter is
					uint8_t size;
					switch(uparam.type) {
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Int: {
							size = sizeof(int);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::UInt: {
							size = sizeof(unsigned int);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float: {
							size = sizeof(float);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Bool: {
							size = sizeof(bool);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Int2: {
							size = sizeof(glm::ivec2);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Int3: {
							size = sizeof(glm::ivec3);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Int4: {
							size = sizeof(glm::ivec4);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::UInt2: {
							size = sizeof(glm::uvec2);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::UInt3: {
							size = sizeof(glm::uvec3);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::UInt4: {
							size = sizeof(glm::uvec4);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float2: {
							size = sizeof(glm::vec2);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float3: {
							size = sizeof(glm::vec3);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float4: {
							size = sizeof(glm::vec4);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float2x2: {
							size = sizeof(glm::mat2);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float3x3: {
							size = sizeof(glm::mat3);
							break;
						}
						case libcacaoasset::Shader::Descriptor::UniformParameter::DataType::Float4x4: {
							size = sizeof(glm::mat4);
							break;
						}
						default: break;
					}

					//Increase buffer size if needed
					sizeTracker = std::max(sizeTracker, (std::size_t)uparam.bufferOffset + size);
				}
				glBindBuffer(GL_UNIFORM_BUFFER, ubo);
				glBufferData(GL_UNIFORM_BUFFER, sizeTracker, nullptr, GL_DYNAMIC_DRAW);
				glBindBuffer(GL_UNIFORM_BUFFER, 0);

				//Bind it to the program
				GLuint materialDataIndex = glGetUniformBlockIndex(program, "MaterialParameters_std140");
				Check<ExternalException>(materialDataIndex != GL_INVALID_INDEX, "Failed to locate material parameters uniform block!");
				uboBinding = (gl->shaderBindingCounter)++;
				glUniformBlockBinding(program, materialDataIndex, uboBinding);
			}

			//Get uniform locations
			transformUloc = glGetUniformLocation(program, "transform.transformMatrix");
			normalMatrixUloc = glGetUniformLocation(program, "transform.normalMatrix");
			handednessUloc = glGetUniformLocation(program, "transform.handedness");
			renderModeUloc = glGetUniformLocation(program, "renderMode.mode");
			Check<ExternalException>(renderModeUloc != -1, "Failed to locate render mode uniform!");

			success = true;
		});
		GPUManager::Get().Submit(std::move(cmd)).get();
	}

	void OpenGLShaderImpl::Discard() {
		std::unique_ptr<OpenGLCommandBuffer> cmd = CBCast<OpenGLCommandBuffer>(CommandBuffer::Create());
		cmd->AddTask([this]() {
			glDeleteBuffers(1, &ubo);
			glDeleteProgram(program);
		});
		GPUManager::Get().Submit(std::move(cmd)).get();
	}

	void OpenGLShaderImpl::Bind(bool transparent) {
		//Bind shader object
		glUseProgram(program);

		//Configure blending and depth
		glEnable(GL_BLEND);
		glCullFace(GL_BACK);
		if(customSettings) {
			glBlendFunc(customSettings->blendUseOne ? GL_ONE : GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			if(customSettings->depth != CustomCompileSettings::Depth::Off) {
				glEnable(GL_DEPTH_TEST);
				glDepthFunc(customSettings->depth == CustomCompileSettings::Depth::Less ? GL_LESS : GL_LEQUAL);
			} else {
				glDisable(GL_DEPTH_TEST);
			}
		} else {
			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LESS);
		}
		if(!transparent) {
			glDepthMask(GL_TRUE);
			glEnable(GL_CULL_FACE);
		} else {
			glDepthMask(GL_FALSE);
			glDisable(GL_CULL_FACE);
		}

		//Bind the globals UBO
		glBindBufferBase(GL_UNIFORM_BUFFER, 0, gl->globalsUBO);

		//Bind our UBO
		if(ubo != UINT32_MAX) glBindBufferBase(GL_UNIFORM_BUFFER, uboBinding, ubo);
	}

	Shader::Impl* OpenGLModule::ConfigureShader() {
		return new OpenGLShaderImpl();
	}
}