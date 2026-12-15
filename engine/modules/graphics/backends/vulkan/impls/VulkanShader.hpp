#pragma once

#include "../VulkanModule.hpp"
#include "Graphics-Private/Shader.impl.hpp"

#include <memory>

namespace Cacao {
	class VulkanShaderImpl : public Shader::Impl {
	  public:
		void Bake(bool& success) override;
		void Discard() override;
		void Bind(VulkanCommandBuffer* vcb, bool transparent);

		//SPIR-V code
		std::vector<uint32_t> spv;

		//Pipeline object and layout
		vk::Pipeline pipelineOpaque;
		vk::Pipeline pipelineTransparent;
		vk::PipelineLayout layout;

		//Descriptor set layout for material data (optional)
		vk::DescriptorSetLayout matLayout;

		//Material data UBO (optional)
		MappedBuffer materialData;
	};
}