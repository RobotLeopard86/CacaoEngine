#include "Cacao/Graphics/Shader.hpp"
#include "Cacao/Core/PAL.hpp"
#include "Cacao/Core/Exceptions.hpp"
#include "Graphics-Private/Shader.impl.hpp"
#include "Core-Private/ResourceManager.impl.hpp"
#include "Core-Private/ImplAccessor.hpp"
#include "Core-Private/PALConfigurables.hpp"

namespace Cacao {
	Shader::Shader(std::vector<unsigned char>&& shaderIR, libcacaoasset::Shader::Descriptor desc, const std::string& addr)
	  : Asset(addr) {
		Check<BadValueException>(ValidateResourceAddr<Shader>(addr), "Resource address is malformed!");
		Check<BadValueException>(!shaderIR.empty(), "Cannot construct a shader with empty data!");

		//Create implementation pointer
		PAL::Get().ConfigureImplPtr(*this);

		//Fill data
		impl->irBuffer = std::move(shaderIR);
		impl->descriptor = desc;
	}

	std::shared_ptr<Shader> Shader::Create(std::vector<unsigned char>&& shaderIR, libcacaoasset::Shader::Descriptor desc, const std::string& addr) {
		std::shared_ptr<Shader> ptr(new Shader(std::move(shaderIR), desc, addr));
		std::lock_guard lk {IMPL(ResourceManager).cacheProtector};
		IMPL(ResourceManager).cache.insert_or_assign(addr, ptr);
		return ptr;
	}

	Shader::~Shader() {
		if(baked) Discard();
	}

	Shader::Shader(Shader&& other)
	  : Asset(other.address) {
		//Steal the implementation pointer
		impl = std::move(other.impl);

		//Copy baking state
		baked = other.baked;
		other.baked = false;

		//Blank out other asset address
		other.address = "";
	}

	Shader& Shader::operator=(Shader&& other) {
		//Implementation pointer
		impl = std::move(other.impl);

		//Baking state
		baked = other.baked;
		other.baked = false;

		//Asset address
		address = other.address;
		other.address = "";

		return *this;
	}

	libcacaoasset::Shader::Descriptor Shader::GetDescriptor() {
		return impl->descriptor;
	}

	void Shader::Bake() {
		Check<BadBakeStateException>(!baked, "Cannot bake a baked shader!");

		impl->Bake(baked);
	}

	void Shader::Discard() {
		Check<BadBakeStateException>(baked, "Cannot discard baked representation of an unbaked shader; it does not exist!");

		baked = false;
		impl->Discard();
	}
}