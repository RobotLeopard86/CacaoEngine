# Get compiler
cpp = meson.get_compiler('cpp')

# Define base lists
engine_srcs = []
engine_public = []
engine_private = []
engine_deps = []
engine_args = []
engine_args_objcpp = []

# Handle data
default_assets = []
subdir('data' / 'assets')
subdir('data' / 'shaders')

# Execute each module
modules = ['core', 'audio', 'graphics', 'io', 'world']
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
    engine_public += module_public
    engine_private += module_private
    engine_deps += module_deps
    engine_args += module_args
    engine_args_objcpp += module_args_objcpp
endforeach

# Merge Objective-C++ args
engine_args_objcpp += engine_args
engine_args_objcpp = engine_args_objcpp.flatten()


# Public SDK generation
sdk_files = []
foreach p : engine_public
    sdk_files += fs.copyfile(p, build_subdir: 'sdk/public/Cacao/' + fs.parent(p), install: true, install_dir: 'include')
endforeach
foreach p : engine_private
    fs.copyfile(p, build_subdir: 'sdk/private/' + fs.parent(p), install: false)
endforeach

# Reflection
engine_reflection = custom_target('cacaoengine.astra.hpp', output: 'cacaoengine.astra.hpp', input: ['modules' / 'world' / 'public' / 'Actor.hpp', 
    'modules' / 'graphics' / 'public'  / 'MeshRenderer.hpp', 'modules' / 'audio' / 'public' / 'AudioPlayer.hpp', 'modules' / 'world' / 'public'  / 'Script.hpp', 
    'modules' / 'core' / 'public' / 'Substitutes.hpp'], console: true, command: [astra.get_variable('astra_generator'), '-c', meson.global_build_root(), 
    '-o', meson.current_build_dir(), '-n', 'cacaoengine', '-p', 'Cacao', '@INPUT@'], install: true, install_dir: 'include' / 'Cacao')

# Engine library
libcacao = shared_library('cacao', sources: [engine_srcs, engine_reflection], include_directories: include_directories('sdk' / 'public', 'sdk' / 'private'), dependencies: engine_deps, cpp_args: engine_args, objcpp_args: engine_args_objcpp, install: true)

# Engine dependency
cacao_dep = declare_dependency(include_directories: include_directories('sdk' / 'public'), link_with: libcacao, sources: [engine_reflection], dependencies: [crossguid_headers, glm_dep, exathread_dep, commonlib_dep, astra_dep])

# Game host executable
subdir('host')