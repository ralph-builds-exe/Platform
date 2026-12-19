*Document Written By: Ralph Desir*

### What are Environment Variables?
Environment Variables are a facility of Linux Systems to set data for programs to use. In the case of The Platform these
Environment Variables are used to setup conditions for the program, such as _"run without window or any graphics"_
`PLATFORM_NO_GRAPHICS`, or _"Open, and read all files from an abstract filesystem:"_ `PLATFORM_PHYSFS_ARCHIVE`.

### How to set an Environment Variables

You can set them ahead of The Platform command like this:
```sh
PLATFORM_PHYSFS_ARCHIVE="Example.7z" platform
```

```sh
PLATFORM_START_PATH="Launch.mrb" platform
```

```sh
PLATFORM_NO_GRAPHICS=true platform
```

```sh
PLATFORM_NO_INPUTS_NAME=true platform
```

```sh
PLATFORM_NO_AUDIO=true platform
```

### Environment Variables
```sh
PLATFORM_PHYSFS_ARCHIVE
```
Use this to set the archive to load files from.

Check the physfs documentation to see which archive formats are available.

```sh
PLATFORM_START_PATH
```
Use this to set a specific script as an entry point; `Start.rb` is the default.

```sh
PLATFORM_NO_GRAPHICS
```
Use this to disable the Graphics Subsystem. This stops the following classes and modules from being defined:

+ Modules
    + `Window`
    + `Renderer`
+ Classes
    + `Point`
    + `Rect`
    + `Color`
    + `Image`
    + `Sprite`
    + `Camera`
    + `Cursor`

```sh
PLATFORM_NO_INPUTS
```
Use this to disable the Inputs Subsystem. This stops the following classes and modules from being defined:

+ Modules
    + `Event`
    + `Event::Keyboard`
    + `Event::KeyboardDevice`
    + `Event::GamepadDevice`
    + `Event::GamepadButton`
    + `Event::GamepadAxis`
    + `Event::GamepadTouchpad`
    + `Event::GamepadSensor`
    + `Event::AudioDevice`
    + `Event::CameraDevice`
    + `Event::MouseDevice`
    + `Event::MouseButton`
    + `Event::MouseMotion`
    + `Event::MouseWheel`
    + `Input`

+ Class
    + `Gamepad`

```sh
PLATFORM_NO_AUDIO
```
Use this to disable the Audio Subsystem. This stops the following classes and modules from being defined:

+ Modules
    + `Mixer`
+ Classes
    + `AudioRecorder`
    + `Sound`
    + `Location`

### Further Reading
---
+ [Physfs Documentation](https://wiki.icculus.org/PhysicsFS3/CategoryPhysicsFS)
