# Get compiler
cpp = meson.get_compiler('cpp')

# Define base lists
engine_srcs = []
engine_public = {}
engine_private = {}
engine_deps = []
engine_args = []
engine_args_objcpp = []

# Handle data
default_assets = []
subdir('data' / 'assets')
subdir('data' / 'shaders')

# Execute each module
modules = ['core', 'audio', 'graphics', 'platform', 'game']
foreach mod : modules
    # Reset module lists
    module_src = []
    module_public = []
    module_private = []
    module_deps = []
    module_args = []
    module_args_objcpp = []

    # Execute module
    subdir('modules' / mod)

    # Add to engine-level lists
    engine_srcs += module_src
    engine_public += {mod: module_public}
    engine_private += {mod: module_private}
    engine_deps += module_deps
    engine_args += module_args
    engine_args_objcpp += module_args_objcpp
endforeach

# Merge Objective-C++ args
engine_args_objcpp += engine_args
engine_args_objcpp = engine_args_objcpp.flatten()

# SDK generation
sdk_files = {}
subdir('sdk' / 'public')
subdir('sdk' / 'private')
sdkdummy_src = ['sdk' / 'dummy.cpp']
foreach _, f : sdk_files
    sdkdummy_src += f
endforeach
sdkdummy = static_library('sdkdummy', sources: sdkdummy_src, install: false)

# Reflection
engine_reflection = custom_target('cacaoengine.astra.hpp', output: 'cacaoengine.astra.hpp', input: [sdk_files['Actor.hpp@game'], 
    sdk_files['MeshRenderer.hpp@graphics'], sdk_files['AudioPlayer.hpp@audio'], sdk_files['Script.hpp@game'], 
    sdk_files['Substitutes.hpp@core']], console: true, command: [astra.get_variable('astra_generator'), '-c', meson.global_build_root(), 
    '-o', meson.current_build_dir(), '-n', 'cacaoengine', '-b', meson.current_build_dir() / 'sdk' / 'public', '@INPUT@'], install: true, install_dir: 'include' / 'Cacao')

# Engine library
libs_headers = include_directories('..' / 'libs' / 'asset' / 'include', '..' / 'libs' / 'image' / 'include', '..' / 'libs' / 'common' / 'include')
libcacao = shared_library('cacao', sources: [engine_srcs, engine_reflection], include_directories: [include_directories('sdk' / 'public', 'sdk' / 'private'), libs_headers], dependencies: engine_deps, cpp_args: engine_args, objcpp_args: engine_args_objcpp, link_whole: sdkdummy, install: true)

# Engine dependency
cacao_dep = declare_dependency(include_directories: [include_directories('sdk' / 'public'), libs_headers], link_with: libcacao, sources: [engine_reflection], dependencies: [crossguid_headers, glm_dep, exathread_dep, commonlib_dep, astra_dep])

# Game host executable
subdir('host')