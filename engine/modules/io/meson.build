# Add module data
module_src += files(
	'src' / 'Input.cpp',
	'src' / 'Window.cpp'
)

module_private += files(
    'private' / 'Input.impl.hpp',
	'private' / 'Window.impl.hpp'
)

module_public += files(
    'public' / 'Input.hpp',
	'public' / 'Window.hpp'
)

# Backends
if host_machine.system() == 'darwin'
	subdir('backends' / 'macos')
elif host_machine.system() == 'windows'
	subdir('backends' / 'win32')
elif linux_windowing.length() == 0
	error('At least one Linux windowing backend must be selected!')
else
	foreach lw : linux_windowing
		subdir('backends' / lw)
	endforeach
endif