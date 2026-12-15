#pragma once

#include "Graphics-Private/Tex2D.impl.hpp"

#include "glad/gl.h"

namespace Cacao {
	class OpenGLTex2DImpl : public Tex2D::Impl {
	  public:
		void Bake(bool& success) override;
		void Discard() override;

		//Texture object
		GLuint gpuTex;

		//Texture format
		GLenum format;
	};
}