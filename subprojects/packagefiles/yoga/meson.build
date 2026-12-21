project('yoga', 'cpp', version: '3.2.2', license: 'MIT', default_options: [ 'cpp_std=c++20', 'b_vscrt=from_buildtype', 'default_library=static', 'warning_level=everything' ])

# Debug macro
if get_option('buildtype').contains('debug')
    add_project_arguments('-DDEBUG', language: 'cpp')
endif

# Windows definitions
if host_machine.system() == 'windows'
    windows_defs = ['-D_DLL', '-D_MT']
	if get_option('buildtype') == 'debug'
		windows_defs += '-D_DEBUG'
		windows_defs += '-D_ITERATOR_DEBUG_LEVEL=2'
        if argsyntax == 'gcc'
		    windows_defs += '-fms-runtime-lib=dll_dbg'
        else
            windows_defs += '/MDd'
        endif
	else
		if argsyntax == 'gcc'
		    windows_defs += '-fms-runtime-lib=dll'
        else
            windows_defs += '/MD'
        endif
	endif
    add_project_arguments(windows_defs, language: 'cpp')
endif

# Android log library
deps = []
if host_machine.system() == 'android'
    deps += meson.get_compiler('cpp').find_library('log', required: true, static: true)
endif

# Compiler settings
if meson.get_compiler('cpp').get_id() == 'msvc'
    add_project_arguments([
        '/Oy-', # Don't omit frame pointers
        '/EHsc', # Standard exception handling
        '/WX', # Warnings as errors
        '/GR-' # Disable RTTI
    ], language: 'cpp')
else
    add_project_arguments([
        '-fno-omit-frame-pointer', # Don't omit frame pointers
        '-fexceptions', # Enable exceptions
        '-Werror', # Warnings as errors
        '-fno-rtti' # Disable RTTI
        '-ffunction-sections' # Separate function sections in binary
        '-fdata-sections' # Separate data sections in binary
    ], language: 'cpp')
    add_project_link_arguments(meson.get_compiler('cpp').get_linker_id().contains('ld64') ? '-Wl,-dead_strip' : '-Wl,--gc-sections')
endif

# Yoga library
yoga_src = [
    'yoga' / 'YGNode.cpp',
    'yoga' / 'YGEnums.cpp',
    'yoga' / 'YGValue.cpp',
    'yoga' / 'YGPixelGrid.cpp',
    'yoga' / 'YGNodeLayput.cpp',
    'yoga' / 'YGConfig.cpp',
    'yoga' / 'YGNodeStyle.cpp',
    'yoga' / 'algorithm' / 'AbsoluteLayout.cpp',
    'yoga' / 'algorithm' / 'CalculateLayout.cpp',
    'yoga' / 'algorithm' / 'Baseline.cpp',
    'yoga' / 'algorithm' / 'Cache.cpp',
    'yoga' / 'algorithm' / 'FlexLine.cpp',
    'yoga' / 'algorithm' / 'PixelGrid.cpp',
    'yoga' / 'debug' / 'AssertFatal.cpp',
    'yoga' / 'debug' / 'Log.cpp',
    'yoga' / 'event' / 'event.cpp',
    'yoga' / 'config' / 'Config.cpp',
    'yoga' / 'node' / 'LayoutResults.cpp',
    'yoga' / 'node' / 'Node.cpp'
]
yogacore = static_library('yogacore', sourcees: yoga_src, pic: true, include_directories: '.')

# Dependency
yoga_dep = declare_dependency(link_with: 'libyoga', include_directories: '.')