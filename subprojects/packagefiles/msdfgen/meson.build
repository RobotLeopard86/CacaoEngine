project('msdfgen', 'cpp', version: '1.13.1', license: 'MIT', , default_options: [ 'cpp_std=c++17', 'b_vscrt=from_buildtype', 'default_library=static', 'warning_level=everything' ])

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

# Core library
core = static_library('msdfgen', sources: [
    'msdfgen.h',
    'core' / 'Bitmap.h',
    'core' / 'Bitmap.hpp',
    'core' / 'BitmapRef.hpp',
    'core' / 'Contour.cpp',
    'core' / 'Contour.h',
    'core' / 'DistanceMapping.cpp',
    'core' / 'DistanceMapping.h',
    'core' / 'EdgeColor.h',
    'core' / 'EdgeHolder.cpp',
    'core' / 'EdgeHolder.h',
    'core' / 'MSDFErrorCorrection.cpp',
    'core' / 'MSDFErrorCorrection.h',
    'core' / 'Projection.cpp',
    'core' / 'Projection.h',
    'core' / 'Range.hpp',
    'core' / 'SDFTransformation.h',
    'core' / 'Scanline.cpp',
    'core' / 'Scanline.h',
    'core' / 'Shape.cpp',
    'core' / 'Shape.h',
    'core' / 'ShapeDistanceFinder.h',
    'core' / 'ShapeDistanceFinder.hpp',
    'core' / 'SignedDistance.hpp',
    'core' / 'Vector2.hpp',
    'core' / 'YAxisOrientation.h',
    'core' / 'arithmetics.hpp',
    'core' / 'base.h',
    'core' / 'bitmap-interpolation.hpp',
    'core' / 'contour-combiners.cpp',
    'core' / 'contour-combiners.h',
    'core' / 'convergent-curve-ordering.cpp',
    'core' / 'convergent-curve-ordering.h',
    'core' / 'edge-coloring.cpp',
    'core' / 'edge-coloring.h',
    'core' / 'edge-segments.cpp',
    'core' / 'edge-segments.h',
    'core' / 'edge-selectors.cpp',
    'core' / 'edge-selectors.h',
    'core' / 'equation-solver.cpp',
    'core' / 'equation-solver.h',
    'core' / 'export-svg.cpp',
    'core' / 'export-svg.h',
    'core' / 'generator-config.h',
    'core' / 'msdf-error-correction.cpp',
    'core' / 'msdf-error-correction.h',
    'core' / 'msdfgen.cpp',
    'core' / 'pixel-conversion.hpp',
    'core' / 'rasterization.cpp',
    'core' / 'rasterization.h',
    'core' / 'render-sdf.cpp',
    'core' / 'render-sdf.h',
    'core' / 'save-bmp.cpp',
    'core' / 'save-bmp.h',
    'core' / 'save-fl32.cpp',
    'core' / 'save-fl32.h',
    'core' / 'save-rgba.cpp',
    'core' / 'save-rgba.h',
    'core' / 'save-tiff.cpp',
    'core' / 'save-tiff.h',
    'core' / 'sdf-error-estimation.cpp',
    'core' / 'sdf-error-estimation.h',
    'core' / 'shape-description.cpp',
    'core' / 'shape-description.h'
], include_directories: include_directories('.', 'core'), cpp_args: [
    '-DMSDFGEN_VERSION=1.13.1',
    '-DMSDFGEN_VERSION_MAJOR=1',
    '-DMSDFGEN_VERSION_MINOR=13',
    '-DMSDFGEN_VERSION_REVISION=1',
    '-DMSDFGEN_COPYRIGHT_YEAR=2026',
    '-DMSDFGEN_USE_CPP11'
], pic: true)
msdfgen_core_dep = declare_dependency(link_with: core, include_directories: include_directories('.'), compile_args: [
    '-DMSDFGEN_VERSION=1.13.1',
    '-DMSDFGEN_VERSION_MAJOR=1',
    '-DMSDFGEN_VERSION_MINOR=13',
    '-DMSDFGEN_VERSION_REVISION=1',
    '-DMSDFGEN_COPYRIGHT_YEAR=2026',
    '-DMSDFGEN_USE_CPP11'
])

# Extensions library
freetype2_dep = dependency('freetype2', static: true, required: true)
ext = static_library('msdfgen-ext', sources: [
    'msdfgen-ext.h',
    'ext' / 'import-font.cpp',
    'ext' / 'import-font.h',
    'ext' / 'import-svg.cpp',
    'ext' / 'import-svg.h',
    'ext' / 'resolve-shape-geometry.cpp',
    'ext' / 'resolve-shape-geometry.h',
    'ext' / 'save-png.cpp',
    'ext' / 'save-png.h',
], pic: true, include_directories: include_directories('.', 'ext'), dependencies: [msdfgen_core_dep, freetype2_dep], cpp_args: [
    '-DMSDFGEN_EXTENSIONS',
    '-DMSDFGEN_DISABLE_SVG',
    '-DMSDFGEN_DISABLE_PNG',
])
msdfgen_ext_dep = declare_dependency(link_with: ext, include_directories: include_directories('.'), compile_args: [
    '-DMSDFGEN_EXTENSIONS',
    '-DMSDFGEN_DISABLE_SVG',
    '-DMSDFGEN_DISABLE_PNG',
])

# Full dependency
msdfgen_dep = declare_dependency(dependencies: [msdfgen_core_dep, msdfgen_ext_dep])