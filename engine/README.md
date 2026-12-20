# Cacao Engine Source Code

## Welcome!
Welcome to the engine source code! This is the code that is actually part of the engine and is used for making games.  
This comprises quite a few components, so this is a guide to help break them down.  

> [!WARNING]
> As a note, the engine is currently undergoing heavy restructuring. Any directories with `OLD` in their names contain code that is now not in use and will eventually be deleted.  
>
> This code will be undergoing active maintennance, updates, and potentially large changes. Do not expect anything in this folder to remain consistent until this notice is removed.  

The engine source code is structured into a few components, which are each described below.

## Modules (`modules`)
The bulk of the engine code is split into modules that help compartmentalize different parts of the engine. Every module has a consistent directory structure. They contain the following directories, which may be omitted depending on the module:
* `public` - The public headers for the module, visible to the client
* `private` - The private headers for the module, visible only to the engine
* `src` - The source code for the module and any module-local headers
* `backends` - The implementations of the module for various platforms.

### Public Headers
The public headers are the interface to the engine. They are to be kept commented and clean as described in the [contributing guide](../CONTRIBUTING.md).  

This is the only place in which Cacao Engine headers can be included without the `Cacao/` prefix; that must be used everywhere else.

Ideally, there should be minimal references to implementation details in the public headers, and classes should use the PIMPL paradigm to deal with this. This is for both ABI stability and general cleanliness.  

The only external libraries that may be referenced in the headers are:
* crossguid
* Exathread
* GLM
* Astra
* Cacao Engine libraries (those in the `libs` directory at the source tree root).

### Core Module (`modules/core`)
This module contains the engine core: the base of the system upon which everything else is built. It contains the most central responsibilities, like the event system, resource manager, platform abstraction layer, logging, and the exceptions framework. It is intentionally limited in scope to keep anything that isn't critical to multiple other modules from bloating it.

### Platform Module (`modules/platform`)
This module handles the engine's communication with the underlying OS, specifically windowing and input for now. It contains several backends described here.

#### macOS Windowing (`modules/platform/backends/macos`)
This is the windowing integration for macOS using the Cocoa API. This is written in Objective-C++ to allow for integration with Apple's APIs while still being able to operate within the Cacao Engine context.

#### X11 Windowing (`modules/platform/backends/x11`)
This is the windowing integration for X11, the legacy windowing system on Linux and other POSIX OSes. It uses the more modern `xcb` library to interface with the X11 server as opposed to the more traditional Xlib library. This backend is enabled by default but may be disabled using the `linux_windowing` build option.

#### Wayland Windowing (`modules/platform/backends/wayland`)
This is the windowing integration for Wayland, the the more modern successor to X11, and the one that should be prioritized. It communicates directly with `libwayland` and uses the `xdg-output-unstable-v1` protocol, as well as `libdecor` for reliable window decorations across all compositors. This backend is enabled by default but may be disabled using the `linux_windowing` build option.

#### Windows Windowing (`modules/platform/backends/win32`)
This is the windowing integration for Windows using the Win32 API. When working in this section, only include `Windows.h` via `Win32Types.hpp`, as that file performs some setup to ensure that the header doesn't cause conflicts.

### Graphics Module (`modules/graphics`)
This module handles all of Cacao Engine's GPU-related work and coordinates the rendering piepline. It also contains the asset classes for GPU-related assets and the components that work with them. It currently supports two rendering APIs via backends.

#### OpenGL Backend (`modules/graphics/backends/opengl`)
The OpenGL backend uses OpenGL 4.1 Core Profile (no OpenGL ES for now), as described in the backends page in the [manual](https://robotleopard86.github.io/CacaoEngine/dev/manual). It is the only common backend across all three major supported platforms, but may in the future lack more advanced features should they be added, simply due to age.  

This also contains the context management code for each of the supported platforms (with the macOS portion being written in Objective-C++). EGL is used on both X11 and Wayland.

#### Vulkan Backend (`modules/graphics/backends/vulkan`)
The Vulkan backend uses Vulkan 1.3+ with widely-available extensions, as described in the backends page in the [manual](https://robotleopard86.github.io/CacaoEngine/dev/manual). It works on both Windows and Linux and (for now) is the primary backend for implementation and use, except on macOS as only OpenGL is supported there at present.

This also contains the WSI (Windowing System Integration) code for each of the supported platforms, which handles surface creation (enabling the display of content to the window).

## Audio Module (`modules/audio`)
This module handles everything related to audio loading and playback, including the global audio manager, sound assets, and the audio player component that facilitates sound playback in-game. It uses OpenAL-Soft for playback across platforms.

## Game Module (`modules/game`)
This module contains the systems that manage the game world and allow for actual game playback. This includes the actor and component systems, world management, and the tick controller. It also handles user scripting.

## Engine Data (`data`)
This directory contains auxiliary assets and data necessary for the engine to use at runtime. These are embedded directly into the Cacao Engine binary. The `shaders` subdirectory contains all of the built-in Cacao Engine shader code, encompassing both rendering pipeline systems, shaders for rendering UI, built-in shader assets, etc. All shader code for the engine is written in [Slang](https://shader-slang.org) and compiled via the [`ce-shaderc`](../tools/shaderc/README.md) tool bundled with the engine. The `assets` subdirectory contains the built-in Cacao Engine assets, including meshes (via models), textures, and fonts. All resources in this directory will be embedded inside of the engine binary.

## Game Host (`host`)
The prebuilt game host is contained here, and is an executable that handles launching games and loading content from the standard bundle structure. This is the executable that is invoked when a game is launched. As Cacao Engine is general-purpose and may be used for other purposes, anything that is strictly focused on supporting standalone titles lives here. It is possible to build other hosts based on the Cacao Engine shared library, but that process is not recommended and undocumented.