# Configure OpenAL-Soft
alsoft_sp = subproject('openal-soft', required: true, default_options: {
	'default_library': 'shared',
	'utils': false,
	'rtkit': 'disabled',
	'sdl2': 'disabled',
	'winmm': 'disabled'
})
alsoft_dep = alsoft_sp.get_variable('openal_dep')

# System libraries
libatomic = cpp.find_library('atomic', required: host_machine.system() == 'linux')
libpipewire = dependency('libpipewire-0.3', method: 'pkg-config', required: run_command([ python, meson.project_source_root() / 'scripts' / 'openal_checkpipewire.py'], check: false).returncode() == 0)
imm32 = cpp.find_library('imm32', required: host_machine.system() == 'windows')
winmm = cpp.find_library('winmm', required: host_machine.system() == 'windows')
apple_audio = dependency('appleframeworks', modules: ['CoreAudio', 'AudioToolbox'], required: host_machine.system() == 'darwin')

# Add module data
module_src += files(
	'src' / 'AudioManager.cpp',
	'src' / 'AudioPlayer.cpp',
	'src' / 'Sound.cpp'
)
module_deps += [
	audiodecode_dep,
	alsoft_dep,
	libatomic,
	libpipewire,
	imm32,
	winmm,
	apple_audio
]

module_private += files(
    'private' / 'AudioPlayer.impl.hpp',
	'private' / 'Sound.impl.hpp'
)

module_public += files(
    'public' / 'AudioManager.hpp',
    'public' / 'AudioPlayer.hpp',
    'public' / 'Sound.hpp'
)
