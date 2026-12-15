# xcb
xcb_dep         = dependency('xcb', required: true)
xcb_ks_dep         = dependency('xcb-keysyms', required: true)
xcb_atom_dep         = dependency('xcb-atom', required: true)
xcb_randr_dep         = dependency('xcb-randr', required: true)

# X11 module
module_src += files('X11Types.hpp', 'X11Window.cpp')
module_deps += [xcb_dep, xcb_ks_dep, xcb_atom_dep, xcb_randr_dep]
module_private += files('X11Types.hpp')

