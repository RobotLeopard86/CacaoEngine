# Glad OpenGL loader
gladgl_dep = subproject('glad-gl', required: true).get_variable('glad_gl_dep')

# Add base OpenGL module info
module_src += files(
	'Commands.cpp',
	'GLSL.cpp',
	'GPU.cpp',
	'OpenGLModule.cpp',
	'impls' / 'OpenGLMesh.cpp',
	'impls' / 'OpenGLTex2D.cpp',
	'impls' / 'OpenGLCubemap.cpp',
	'impls' / 'OpenGLShader.cpp',
	'impls' / 'OpenGLMaterial.cpp'
)
module_deps += gladgl_dep
module_args_objcpp += ['-Wno-deprecated-declarations', '-DGL_SILENCE_DEPRECATION']

# Add platform-specific info
if host_machine.system() == 'windows'
    module_src += files('ctx' / 'WGL.cpp')
	module_deps += [cpp.find_library('gdi32', required: true), cpp.find_library('opengl32', required: true), subproject('glad-wgl', required: true).get_variable('glad_wgl_dep')]
elif host_machine.system() == 'darwin'
    module_src += files('ctx' / 'MacOS.mm')
elif host_machine.system() == 'linux'
	module_src += files('ctx' / 'EGL.cpp')
	module_deps += dependency('egl', required: true)
	if linux_windowing.contains('wayland')
		engine_deps += dependency('wayland-egl', required: true)
	endif
else
    error('Unsupported platform for OpenGL module!')
endif