#pragma once

#include "Graphics-Private/Cubemap.impl.hpp"

#include "glad/gl.h"

namespace Cacao {
	class OpenGLCubemapImpl : public Cubemap::Impl {
	  public:
		void Bake(bool& success) override;
		void Discard() override;

		//Texture object
		GLuint gpuTex;
	};
}