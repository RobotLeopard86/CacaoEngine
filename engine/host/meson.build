# Extra arguments for Windows
cppargs = []
if host_machine.system() == 'windows' and get_option('windows_noconsole') == true
	cppargs += '-DWIN_NOCONSOLE'
endif

# Dynalo (dynamic library loader) dependency
dynalo_dep = subproject('dynalo', required: true).get_variable('dynalo_dep')

# Reflection
gamehost_reflection = custom_target('cacaogamehost.astra.hpp', output: 'cacaogamehost.astra.hpp',
	input: ['Host.hpp'], console: true, command: [astra.get_variable('astra_generator'), '-c', meson.global_build_root(), '-o',
	meson.current_build_dir(), '-n', 'cacaogamehost', '-b', meson.current_source_dir(), '-s', engine_reflection[0].full_path().replace('hpp', 'json'), '@INPUT@'], depends: engine_reflection)

# Cacao game host
rpath = host_machine.system() == 'darwin' ? '@executable_path' : '$ORIGIN'
gamehost_exe = executable('gamehost', sources: [
	'Launcher.cpp',
	'Loader.cpp',
	'Host.cpp',
	'Host.hpp',
	gamehost_reflection
], dependencies: [cacao_dep, yaml_cpp, cli11_dep, dynalo_dep, asset_dep], cpp_args: cppargs, build_rpath: rpath, install_rpath: rpath, install: true)

# Dependency
gamehost_dep = declare_dependency(sources: ['abi' / 'ABIHandshake.cpp', 'abi' / 'ABI.hpp'], dependencies: cacao_dep, compile_args: bt.contains('debug') ? '-D_DEBUG' : '-DNDEBUG')

# License file
licenses = custom_target('cacaolicenses.txt', command: [python, meson.project_source_root() / 'scripts' / 'licensecombiner.py', '@OUTPUT@'], output: 'cacaolicenses.txt', build_by_default: true, input: [
	meson.project_source_root() / 'scripts' / 'licensecombiner.py',
	meson.project_source_root() / 'licenses' / 'CANARY.txt'
])

# Make list of host files
hostfiles_list = [gamehost_exe, libcacao, alsoft_sp.get_variable('openal_lib'), licenses]
hostfiles_paths = []
hostfiles_names = []
foreach file : hostfiles_list
	hostfiles_paths += file.full_path()
	if file.full_path() != gamehost_exe.full_path()
		hostfiles_names += fs.name(file.full_path())
	endif
endforeach
hostfiles_paths_str = '\n'.join(hostfiles_paths) + '\n'
hostfiles_data = configuration_data()
hostfiles_data.set('files', hostfiles_paths_str)
hostfiles = configure_file(input: 'hostfiles_template.txt', output: 'hostfiles.txt', configuration: hostfiles_data)

# Data for games to use for setup using the game host
meson.override_find_program('_cacao_hsetup', files(meson.project_source_root() / 'scripts' / 'hostsetup.py'))
hostdata = {
	'setup_script': find_program('_cacao_hsetup', required: true),
	'filelist': hostfiles,
	'files': hostfiles_list,
	'filenames': hostfiles_names
}