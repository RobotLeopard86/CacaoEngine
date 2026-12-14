#pragma once

#include <string>
#include <unordered_map>
#include <functional>

#include "Cacao/Graphics/Material.hpp"
#include "DllHelper.hpp"
#include "Cacao/Graphics/GPU.hpp"
#include "Cacao/Core/PAL.hpp"

#include "Cacao/Graphics/Mesh.hpp"
#include "Cacao/Graphics/Tex2D.hpp"
#include "Cacao/Graphics/Cubemap.hpp"
#include "GPUManager.hpp"
#include "Cacao/Graphics/Shader.hpp"
#include "Cacao/Graphics/Material.hpp"

namespace Cacao {
	class CACAO_API PALModule {
	  public:
		const std::string id;

		virtual void Init() = 0;
		virtual void Term() = 0;
		virtual void Connect() = 0;
		virtual void Disconnect() = 0;
		virtual void Destroy() = 0;
		virtual void SetVSync(bool state) = 0;
		virtual std::unique_ptr<CommandBuffer> CreateCmdBuffer() = 0;

		//==================== IMPL POINTER CONFIGURATION ====================
		virtual Mesh::Impl* ConfigureMesh() = 0;
		virtual Tex2D::Impl* ConfigureTex2D() = 0;
		virtual Cubemap::Impl* ConfigureCubemap() = 0;
		virtual Shader::Impl* ConfigureShader() = 0;
		virtual Material::Impl* ConfigureMaterial() = 0;
		virtual GPUManager::Impl* ConfigureGPUManager() = 0;

		virtual ~PALModule() {}

		bool Initialized() {
			return didInit;
		}
		bool Connected() {
			return connected;
		}

	  protected:
		PALModule(const std::string& id)
		  : id(id), didInit(false), connected(false) {}

		bool didInit;
		bool connected;
	};

	struct PAL::Impl {
		std::shared_ptr<PALModule> mod;
		std::unordered_map<std::string, std::function<std::shared_ptr<PALModule>()>> registry;
	};
}
