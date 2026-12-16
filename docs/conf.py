from textwrap import dedent
import os

version = os.environ.get("BUILDVER", default="dev")
project = 'Cacao Engine'
copyright = '2025 Owen Z. Siebers'
author = 'Owen Z. Siebers (RobotLeopard86)'
release = version

extensions = [
	'breathe',
	'exhale',
	'myst_parser'
]

templates_path = ['_templates']
exclude_patterns = ['_build', 'Thumbs.db', '.DS_Store', 'README.md', 'LICENSE.md', '.venv', 'myexhale']

html_theme = 'pydata_sphinx_theme'
html_title = "Cacao Engine Docs"
html_favicon = "../cacaologo.png"
html_permalinks_icon = "<span/>"
html_use_index = False
html_domain_indices = False
html_copy_source = False
html_static_path = ["assets"]
html_css_files = ["fonts.css"]

breathe_projects = {
    "Cacao Engine": "./_doxy/cacao/xml",
    "libcacaoasset": "./_doxy/asset/xml",
    "libcacaocommon": "./_doxy/commonlib/xml",
    "libcacaoaudiodecoder": "./_doxy/audiodecoder/xml",
    "libcacaoimage": "./_doxy/image/xml"
}
breathe_default_project = "Cacao Engine"

exhale_args = {
    "containmentFolder":     "unknown",
    "rootFileName":          "root.rst",
    "doxygenStripFromPath":  "../",
    "rootFileTitle":         "Unknown",
    "createTreeView":        True,
    "exhaleExecutesDoxygen": True,
    "exhaleDoxygenStdin":    "",
}

exhale_projects_args = {
    "Cacao Engine": {
        "exhaleDoxygenStdin": dedent('''
									INPUT = ../engine/modules/audio/public,../engine/modules/core/public,../engine/modules/game/public,../engine/modules/graphics/public,../engine/modules/platform/public
									HIDE_UNDOC_MEMBERS = YES
									MAX_INITIALIZER_LINES = 0
									EXCLUDE_SYMBOLS = CACAO_KEY*,CACAO_BUTTON*,GLM*,std*,CACAO_API,ASTRASETUP,ASTRA_REFLECT,ASTRA_IGNORE,ASTRA_ALIAS,SerializedSubstitute*,astra*
                                    ENABLE_PREPROCESSING = YES
									MACRO_EXPANSION = YES
									EXPAND_ONLY_PREDEF = YES
                                    EXTRACT_PRIVATE = YES
									PREDEFINED += CACAO_API=
                                    PREDEFINED += ASTRASETUP=
                                    PREDEFINED += ASTRA_REFLECT=
                                    PREDEFINED += ASTRA_IGNORE=
                                    PREDEFINED += ASTRA_ALIAS=
									'''),
        "containmentFolder": "./api",
        "rootFileTitle": "API Reference"
    },
    "libcacaoasset": {
        "exhaleDoxygenStdin": dedent('''
									INPUT = ../libs/asset/include
									HIDE_UNDOC_MEMBERS = YES
									MAX_INITIALIZER_LINES = 0
                                    EXCLUDE_SYMBOLS = std*,CACAO_API
                                    PREDEFINED += CACAO_API=
									'''),
        "containmentFolder": "./libapis/asset",
        "rootFileTitle": "Cacao Assets Library API",
        "afterTitleDescription": ".. note:: ``libcacoasset`` makes use of Jaguar types. Refer to the `Jaguar documentation <https://robotleopard86.github.io/Jaguar/>`__ for further information."
    },
     "libcacaoimage": {
        "exhaleDoxygenStdin": dedent('''
									INPUT = ../libs/image/include
									HIDE_UNDOC_MEMBERS = YES
									MAX_INITIALIZER_LINES = 0
                                    EXCLUDE_SYMBOLS = std*,CACAO_API
                                    PREDEFINED += CACAO_API=
									'''),
        "containmentFolder": "./libapis/image",
        "rootFileTitle": "Cacao Images Library API",
        "afterTitleDescription": ".. note:: As per the license obligations of ``libjpeg-turbo``, we are required to state:\n\n\t**This software is based in part on the work of the Independent JPEG Group.**"
    },
     "libcacaoaudiodecoder": {
        "exhaleDoxygenStdin": dedent('''
									INPUT = ../libs/audiodecoder/include
									HIDE_UNDOC_MEMBERS = YES
									MAX_INITIALIZER_LINES = 0
                                    EXCLUDE_SYMBOLS = std*,CACAO_API
                                    PREDEFINED += CACAO_API=
									'''),
        "containmentFolder": "./libapis/audiodecoder",
        "rootFileTitle": "Cacao Audio Decoder Library API"
    },
     "libcacaocommon": {
        "exhaleDoxygenStdin": dedent('''
									INPUT = ../libs/common/include
									HIDE_UNDOC_MEMBERS = YES
									MAX_INITIALIZER_LINES = 0
                                    EXCLUDE_SYMBOLS = std*,CACAO_API
                                    PREDEFINED += CACAO_API=
									'''),
        "containmentFolder": "./libapis/common",
        "rootFileTitle": "Cacao Common Utilities API"
    }
}

primary_domain = 'cpp'
highlight_language = 'cpp'

html_context = {
   "default_mode": "dark"
}

html_theme_options = {
    "logo": {
        "text": "Cacao Engine Documentation",
        "image_light": "assets/logo_light.png",
        "image_dark": "assets/logo_dark.png",
    },
    "icon_links": [
        {
            "name": "GitHub",
            "url": "https://github.com/RobotLeopard86/CacaoEngine",
            "icon": "fa-brands fa-github",
            "type": "fontawesome",
        }
   ],
   "navbar_end": ["navbar-icon-links", "version-switcher"],
   "switcher": {
        "version_match": version,
        "json_url": "https://raw.githubusercontent.com/RobotLeopard86/CacaoEngine/refs/heads/dev/docs/switcher.json"
    }
}
