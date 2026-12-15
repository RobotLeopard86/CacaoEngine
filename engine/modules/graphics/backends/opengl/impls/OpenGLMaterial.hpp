#pragma once

#include "Graphics-Private/Material.impl.hpp"

#include "glad/gl.h"

namespace Cacao {
	class OpenGLMaterialImpl : public Material::Impl {
	  public:
		void Apply(CommandBuffer* cmd) override;
	};
}