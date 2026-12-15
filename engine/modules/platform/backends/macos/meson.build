# Frameworks
apple = dependency('appleframeworks', modules : ['Cocoa', 'IOKit', 'CoreFoundation', 'GameController'])

# macOS module
module_src += files('MacOSTypes.hpp', 'MacOSWindow.mm')
module_deps += apple
module_private += files('MacOSTypes.hpp')