*Document Written By: Ralph Desir*

![Header](https://i.imgur.com/m6hEuEI.png)

### Platform

### Introduction

The Platform is a lightweight *Ruby interpreter* based on [*mruby*](https://mruby.org/) and its low-memory footprint
[virtual machine](https://github.com/mruby/mruby/blob/master/doc/internal/architecture.md#virtual-machine). It's built
on top of [*SDL3*](https://github.com/libsdl-org/SDL) and [*physfs*](https://github.com/icculus/physfs) for built-in
hardware and filesystem abstraction. This makes it good for:

+ Game Engines
+ Home Labbing
+ Embedded Systems
+ Robotics
+ Desktop and Mobile Applications

### Dependencies

The Platform depends on these packages:

+ [`platform-mruby`](https://github.com/ralph-builds-exe/platform-mruby)
    + A Custom Ruby Configuration
        + Selected Ruby Standard Library components
        + Ruby's Metaprogramming Features
+ [`SDL3`](https://github.com/libsdl-org/SDL/tree/release-3.4.x)
    + Cross-platform multimedia library
    + Provides a unified API for graphics, input, audio, and other platform facilities
+ [`PhysFS`](https://github.com/icculus/physfs/tree/stable-3.2)
    + Abstract virtual filesystem
    + Provides a unified interface for accessing files from directories, archives, and other
    sources
+ [`sdl3-mixer`](https://github.com/libsdl-org/SDL_mixer/tree/release-3.2.x)
    + Audio mixing library for SDL3
    + Provides additional functionality for playing and mixing audio

---

### Getting Started

*Ruby is required to run the `rake` tasks. To get a list of each task as well as a brief description run this command:*
`rake -T`.

#### Build (Silently):

```ruby
rake -s
```

To get started go to the file called `Start.rb` and paste in this code:

```ruby
Log.info 'Hello, world!'
```

Then run by running this command in the terminal:

```sh
./platform
```

#### Install (Silently):
*The default install path is to `$HOME/.local`. This can be changed by using the `PREFIX` environment variable.*
```ruby
rake -s install
```

---

You don't have to read these documents in any specific order, but if you did you could read them in this order:

### Foundational Knowledge

+ [Basic Understanding](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Basic-Understanding.md)
+ [CONTRIBUTING](https://github.com/ralph-builds-exe/Platform?tab=contributing-ov-file)

### Creating A Build

+ [Rakefile](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Rakefile.md)
+ [Build From Source](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md)

### Reference Documentation

+ [Environment Variables](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Environment-Variables.md)
+ [Native API](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Native.md)
+ [Internal C API](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Internal.md)
+ [Properties](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Properties.md)
+ [General Subsystem](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/General-Subsystem.md)
+ [Graphics Subsystem](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/Graphics-Subsystem.md)
+ [Audio Subsystem](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/Audio-Subsystem.md)
+ [Input Subsystem](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/Input-Subsystem.md)
+ [Testing Framework](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Tests.md)
+ [Examples](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Examples.md)
