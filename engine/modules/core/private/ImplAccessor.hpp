#pragma once

#include "Cacao/Graphics/GPU.hpp"
#include "Cacao/Platform/Window.hpp"
#include "Cacao/Core/ResourceManager.hpp"
#include "Cacao/Core/PAL.hpp"
#include "Cacao/Audio/Sound.hpp"
#include "Cacao/Graphics/Mesh.hpp"
#include "Cacao/Graphics/Tex2D.hpp"
#include "Cacao/Graphics/Cubemap.hpp"
#include "Cacao/Graphics/Model.hpp"
#include "Cacao/Platform/Input.hpp"
#include "Cacao/Game/TickController.hpp"
#include "Cacao/Graphics/Shader.hpp"
#include "Cacao/Graphics/Material.hpp"
#include "Cacao/Game/World.hpp"

#define IMPL(tp, ...) ImplAccessor::Get().Get##tp(__VA_ARGS__)
#define RES_IMPL(tp, backend, var) static_cast<backend##tp##Impl&>(IMPL(tp, var))
#define WIN_IMPL(tp) static_cast<tp##WindowImpl&>(ImplAccessor::Get().GetWindow())
#define GPU_IMPL(tp) static_cast<tp##GPU&>(ImplAccessor::Get().GetGPUManager())

#define IA_MKGETTER(tp)         \
	tp::Impl& Get##tp(tp& _o) { \
		return *_o.impl;        \
	}
#define IA_MKGETTER_SINGLE(tp)  \
	tp::Impl& Get##tp() {       \
		return *tp::Get().impl; \
	}

namespace Cacao {
	class ImplAccessor {
	  public:
		static ImplAccessor& Get();

		ImplAccessor(const ImplAccessor&) = delete;
		ImplAccessor(ImplAccessor&&) = delete;
		ImplAccessor& operator=(const ImplAccessor&) = delete;
		ImplAccessor& operator=(ImplAccessor&&) = delete;

		//Singletons
		IA_MKGETTER_SINGLE(Window)
		IA_MKGETTER_SINGLE(ResourceManager)
		IA_MKGETTER_SINGLE(PAL)
		IA_MKGETTER_SINGLE(GPUManager)
		IA_MKGETTER_SINGLE(Input)
		IA_MKGETTER_SINGLE(TickController)

		//Resources
		IA_MKGETTER(Sound)
		IA_MKGETTER(Mesh)
		IA_MKGETTER(Tex2D)
		IA_MKGETTER(Cubemap)
		IA_MKGETTER(Model)
		IA_MKGETTER(Shader)
		IA_MKGETTER(World)
		IA_MKGETTER(Material)

	  private:
		ImplAccessor();
	};
}

#undef IA_MKGETTER
#undef IA_MKGETTER_SINGLE