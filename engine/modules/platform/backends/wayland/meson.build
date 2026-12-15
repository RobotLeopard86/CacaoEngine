# Wayland and libdecor (decoration manager)
wayland_client  = dependency('wayland-client', required: true)
xkbcommon_dep   = dependency('xkbcommon', required: true)

# Configure libdecor
libdecor = subproject('libdecor', required: true, default_options: {
	'demo': false,
	'gtk': 'disabled'
})
libdecor_dep = libdecor.get_variable('libdecor_dep')
desktopsettings = libdecor.get_variable('desktop_settings_dep')

# xdg-output protocol
wl = import('wayland')
xdgoutxml = wl.find_protocol('xdg-output', state: 'unstable', version: 1)
xdg_output = wl.scan_xml(xdgoutxml, client: true, include_core_only: false)
xdg_output_h = xdg_output[1]
xdg_output_dep = declare_dependency(sources: xdg_output_h)

# Wayland module
module_src += files('WaylandTypes.hpp', 'WaylandWindow.cpp')
module_src += xdg_output
module_deps += [wayland_client, xkbcommon_dep, libdecor_dep, desktopsettings, xdg_output_dep]
module_private += files('WaylandTypes.hpp')