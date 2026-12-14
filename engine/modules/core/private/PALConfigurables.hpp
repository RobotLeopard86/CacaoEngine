#pragma once

#include "Cacao/Core/PAL.hpp"
#include "Cacao/Graphics/Mesh.hpp"
#include "Cacao/Graphics/Tex2D.hpp"
#include "Cacao/Graphics/Cubemap.hpp"
#include "Cacao/Graphics/GPU.hpp"
#include "Cacao/Graphics/Shader.hpp"
#include "Cacao/Graphics/Material.hpp"

namespace Cacao {
	template<>
	void PAL::ConfigureImplPtr<GPUManager>(GPUManager&);

	template<>
	void PAL::ConfigureImplPtr<Mesh>(Mesh&);

	template<>
	void PAL::ConfigureImplPtr<Tex2D>(Tex2D&);

	template<>
	void PAL::ConfigureImplPtr<Cubemap>(Cubemap&);

	template<>
	void PAL::ConfigureImplPtr<Shader>(Shader&);

	template<>
	void PAL::ConfigureImplPtr<Material>(Material&);
}