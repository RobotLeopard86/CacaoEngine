# Obtain compiler
cpp = meson.get_compiler('cpp')

# Reflection
engine_reflection = custom_target('cacaoengine.astra.hpp', output: 'cacaoengine.astra.hpp',
	input: ['include' / 'Cacao' / 'Actor.hpp', 'include' / 'Cacao' / 'MeshRenderer.hpp', 'include' / 'Cacao' / 'AudioPlayer.hpp', 'include' / 'Cacao' / 'Script.hpp', 'include' / 'Cacao' / 'Substitutes.hpp'], console: true, command: [astra.get_variable('astra_generator'), '-c', meson.global_build_root(), '-o', 
	meson.current_build_dir(), '-n', 'cacaoengine', '-p', 'Cacao', '@INPUT@'], 
	install: true, install_dir: 'include' / 'Cacao')

# Engine headers
engine_headers = include_directories('include', '..' / 'libs' / 'asset' / 'include', '..' / 'libs' / 'image' / 'include', '..' / 'libs' / 'common' / 'include')
install_subdir('include' / 'Cacao', install_dir: 'include')
install_subdir(meson.current_build_dir() / 'astra_generated', install_dir: 'include' / 'Cacao')
install_subdir('..' / 'libs' / 'asset' / 'include', install_dir: 'include', strip_directory: true)
install_subdir('..' / 'libs' / 'common' / 'include', install_dir: 'include' / 'libcacaocommon', strip_directory: true)
install_subdir('..' / 'libs' / 'image' / 'include', install_dir: 'include', strip_directory: true)
install_subdir('..' / 'libs' / 'audiodecoder' / 'include', install_dir: 'include', strip_directory: true)

# Headers private to modules
module_private_headers = include_directories('src' / 'private')

# Define data for modules to write into
engine_inc = [engine_headers, module_private_headers]
engine_srcs = [engine_reflection]
engine_args = []
engine_args_objcpp = []
engine_deps = []

# Assets and shaders go first so that they can be included
subdir('data' / 'assets')
subdir('data' / 'shaders')

# Always-included core module
subdir('modules' / 'core' / 'src')

# Windowing modules
windowing_deps = []
if host_machine.system() == 'windows'
    subdir('modules' / 'io' / 'win32')
elif host_machine.system() == 'darwin'
    subdir('modules' / 'io' / 'macos')
elif host_machine.system() == 'linux'
    if linux_windowing.length() <= 0
        error('At least one Linux windowing system must be enabled!')
    endif
    foreach lw : linux_windowing
        subdir('modules' / 'io' / lw)
    endforeach
else
    error('Unsupported platform!')
endif

# Merge Objective-C++ args
engine_args_objcpp += engine_args
engine_args_objcpp = engine_args_objcpp.flatten()

# Graphics backends
gfx_deps = []
foreach b : backends
    subdir('src' / b)
endforeach

# Engine library
libcacao = shared_library('cacao', sources: engine_srcs, include_directories: engine_inc, dependencies: engine_deps, cpp_args: engine_args, objcpp_args: engine_args_objcpp, install: true)
cacao_dep = declare_dependency(include_directories: engine_headers, link_with: libcacao, sources: [engine_reflection], dependencies: [crossguid_headers, glm_dep, exathread_dep, commonlib_dep, astra_dep])

# Game runtime
subdir('runtime')