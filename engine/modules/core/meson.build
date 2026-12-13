# Configure spdlog
spdlog_dep = subproject('spdlog', required: true, default_options: {
	'default_library': 'static',
	'tests': 'disabled',
	'compile_library': false,
	'std_format': 'disabled'
}).get_variable('spdlog_dep')

# Exathread, glm, high_resolution_sleep, eternal
exathread_dep = subproject('exathread', required: true).get_variable('exathread_dep')
glm_dep = subproject('glm', required: true).get_variable('glm_dep')
eternal_dep = subproject('eternal', required: true).get_variable('eternal_dep')

# Configure icu
icu_sp = subproject('icu', required: true, default_options: ['default_library=static'])
icu_dep = icu_sp.get_variable('icuuc_dep')

# Configure FreeType
freetype_sp = subproject('freetype2', required: true, default_options: ['default_library=static', 'png=disabled', 'zlib=disabled', 'brotli=disabled', 'bzip2=disabled', 'harfbuzz=disabled'])
freetype_dep = freetype_sp.get_variable('freetype_dep')

# Configure Harfbuzz
harfbuzz_sp = subproject('harfbuzz', required: true, default_options: ['default_library=static', 'freetype=enabled', 'cairo=disabled', 'graphite2=disabled', 'glib=disabled', 'gobject=disabled', 'chafa=disabled', 'icu=enabled', 'gdi=disabled', 'directwrite=disabled', 'coretext=disabled', 'wasm=disabled', 'tests=disabled', 'introspection=disabled', 'docs=disabled', 'utilities=disabled'])
harfbuzz_dep = harfbuzz_sp.get_variable('libharfbuzz_dep')
harfbuzz_icu_dep = harfbuzz_sp.get_variable('libharfbuzz_icu_dep')
harfbuzz_sub_dep = harfbuzz_sp.get_variable('libharfbuzz_subset_dep')

# System libraries
libdl = cpp.find_library('dl', required: host_machine.system() != 'windows', static: true)
versionlib = cpp.find_library('version', required: host_machine.system() == 'windows')
setupapi = cpp.find_library('setupapi', required: host_machine.system() == 'windows')

# Add module data
module_src += files(
	'src' / 'expf.c',
	'src' / 'BuiltinAssets.cpp',
	'src' / 'CodeRegistry.cpp',
	'src' / 'Engine.cpp',
	'src' / 'EventManager.cpp',
	'src' / 'Log.cpp',
	'src' / 'Misc.cpp',
	'src' / 'PAL.cpp',
	'src' / 'ResourceManager.cpp'
)
module_src += [shaderbasemod, vertex_pipeline, fragment_pipeline, default_assets]

module_deps += [
	astra_dep,
	crossguid,
	asset_dep,
	commonlib_dep,
	glm_dep,
	spdlog_dep,
	exathread_dep,
	eternal_dep,
	icu_dep,
	freetype_dep,
	harfbuzz_dep,
	harfbuzz_icu_dep,
	harfbuzz_sub_dep,
	libdl,
	versionlib,
	setupapi
]

module_private += files(
    'private' / 'ImplAccessor.hpp',
    'private' / 'PAL.impl.hpp',
    'private' / 'PALConfigurables.hpp',
    'private' / 'ResourceManager.impl.hpp',
    'private' / 'SafeGetenv.hpp',
    'private' / 'SingletonGet.hpp'
)

module_public += files(
    'public' / 'Asset.hpp',
    'public' / 'CodeRegistry.hpp',
    'public' / 'Engine.hpp',
    'public' / 'Event.hpp',
    'public' / 'EventConsumer.hpp',
    'public' / 'EventManager.hpp',
    'public' / 'Exceptions.hpp',
    'public' / 'Identity.hpp',
    'public' / 'Log.hpp',
    'public' / 'MultiFuture.hpp',
    'public' / 'PAL.hpp',
    'public' / 'Resource.hpp',
    'public' / 'ResourceManager.hpp',
    'public' / 'Substitutes.hpp',
    'public' / 'TickController.hpp'
)
