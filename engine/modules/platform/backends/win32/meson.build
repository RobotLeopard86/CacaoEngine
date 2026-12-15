# kernel32.lib and user32.lib
kernel32 = cpp.find_library('kernel32', required: true)
user32 = cpp.find_library('user32', required: true)

# Win32 module
module_src += files('Win32Types.hpp', 'Win32Window.cpp')
module_deps += [kernel32, user32]
module_private += files('Win32Types.hpp')