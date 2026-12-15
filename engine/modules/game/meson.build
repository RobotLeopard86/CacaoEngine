# Add module data
module_src += files(
	'src' / 'Actor.cpp',
	'src' / 'Cameras.cpp',
	'src' / 'TickController.cpp',
	'src' / 'Transform.cpp',
	'src' / 'World.cpp'
)

module_private += files(
    'private' / 'TickController.impl.hpp',
	'private' / 'World.impl.hpp'
)

module_deps = [
	yaml_cpp
]

module_public += files(
    'public' / 'Actor.hpp',
	'public' / 'Camera.hpp',
	'public' / 'OrthographicCamera.hpp',
	'public' / 'PerspectiveCamera.hpp',
	'public' / 'Script.hpp',
	'public' / 'TickController.hpp',
	'public' / 'Transform.hpp',
	'public' / 'World.hpp',
	'public' / 'WorldManager.hpp',
)
