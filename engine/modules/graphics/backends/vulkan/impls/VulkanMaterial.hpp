#pragma once

#include "Graphics-Private/Material.impl.hpp"

#include "../VulkanModule.hpp"

namespace Cacao {
	class VulkanMaterialImpl : public Material::Impl {
	  public:
		void Apply(CommandBuffer* cmd) override;
	};
}