# Configure assimp
assimp_sp = subproject('assimp', required: true)
assimp_dep = assimp_sp.get_variable('assimp_dep')

# Configure mikktspace
mikktspace_dep = subproject('mikktspace', required: true).get_variable('mikktspace_dep')

# Add module data
module_src += files(
	'src' / 'Cubemap.cpp',
	'src' / 'GPU.cpp',
	'src' / 'Material.cpp',
	'src' / 'Mesh.cpp',
	'src' / 'Model.cpp',
	'src' / 'Shader.cpp',
	'src' / 'Targetgen.cpp',
	'src' / 'Tex2D.cpp',
)

module_deps += [
	assimp_dep,
	mikktspace_dep,
	image_dep,
	slang_dep,
	spirv_cross
]

module_private += files(
    'private' / 'BackendCommon.hpp',
	'private' / 'CommandBufferCast.hpp',
	'private' / 'RenderDoc.hpp',
	'private' / 'Cubemap.impl.hpp',
	'private' / 'GPUManager.impl.hpp',
	'private' / 'Material.impl.hpp',
	'private' / 'Mesh.impl.hpp',
	'private' / 'Shader.impl.hpp',
	'private' / 'Targetgen.hpp',
	'private' / 'Tex2D.impl.hpp'
)

module_public += files(
    'public' / 'Cubemap.hpp',
	'public' / 'GPU.hpp',
	'public' / 'Material.hpp',
	'public' / 'Mesh.hpp',
	'public' / 'MeshRenderer.hpp',
	'public' / 'Model.hpp',
	'public' / 'Shader.hpp',
	'public' / 'Tex2D.hpp',
)

# Backends
foreach backend : backends
	subdir('backends' / backend)
endforeach