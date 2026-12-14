# Sandbox reflection
sandbox_reflection = custom_target('sandbox.astra.hpp', output: 'sandbox.astra.hpp',
	input: ['src' / 'rotator.hpp', 'src' / 'selfspinner.hpp'], console: true, command: [astra.get_variable('astra_generator'), '-c', meson.global_build_root(), '-o', 
	meson.current_build_dir(), '-n', 'sandbox', '-b', meson.current_source_dir() / 'src', '-s', engine_reflection[0].full_path().replace('hpp', 'json'), '@INPUT@'], depends: engine_reflection)

# Game binary
sandbox = shared_module('sandbox', sources: [
    'src' / 'sandbox.cpp',
    'src' / 'rotator.cpp',
    'src' / 'selfspinner.cpp',
    sandbox_reflection
], include_directories: 'src', dependencies: gamehost_dep, name_prefix: '', install: false)

# Copy runtime executable
custom_target('sandbox_rtsetup', command: [hostdata['setup_script'], hostdata['filelist'], meson.current_build_dir(), '@OUTPUT0@'], output: [host_machine.system() == 'windows' ? 'sandbox.exe' : 'sandbox', hostdata['filenames']], build_by_default: true, depends: hostdata['files'])

# Specfile
spec = configuration_data()
spec.set('BINPATH', fs.relative_to(sandbox, meson.current_build_dir()))
spec.set('ID', 'net.rl86.CacaoSandbox')
spec.set('TITLE', 'Cacao Engine Sandbox Application')
spec.set('VERSION', meson.project_version())
configure_file(input: 'cacaospec.yml.in', output: 'cacaospec.yml', configuration: spec)

# Resource configuration
subdir('assets')
subdir('packs')
subdir('worlds')