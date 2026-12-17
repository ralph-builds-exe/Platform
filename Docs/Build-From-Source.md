*Document Written By: Ralph Desir*

### Table Of Contents

+ [Introduction](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#introduction)
+ [Dependencies](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#dependencies)
+ [Setting Things Up On Windows](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#setting-things-up-on-windows)
+ [Setting Things Up On MacOS](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#setting-things-up-on-macos)
+ [Getting Base Development Tools](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-base-development-tools)
+ [Setup Safe Install Path](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#setup-safe-install-path)
+ [Getting Ruby](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-ruby)
+ [Getting SDL3](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-sdl3)
+ [Getting SDL3_mixer](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-sdl3_mixer)
+ [Getting Physfs](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-physfs)
+ [Getting platform-mruby](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-platform-mruby)
+ [Getting The Platform](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md#getting-the-platform)

### Introduction

There's no plan to deliver an official pre-built binary package, it must be compiled from source. This can be done in many
different ways if you're already experienced with building from source, but in order to keep this simple, this guide will
focus on one of those ways. More experienced people can skip to different parts of this if they wish. The majority of this
guide focuses on building on Linux based systems. As such, there are sections of this guide for setting up a Linux-like
environment on Windows and for specific prerequisite tools needed to build on MacOS. After that set up you should be
able to follow the rest of the guide, even if you're not on Linux! If not, don't be afraid to send me an
[issue]()!

### Dependencies

+ [`Ruby`](https://cache.ruby-lang.org/pub/ruby/4.0/ruby-4.0.2.tar.gz)
  + Used for building The Platform.
+ [`platform-mruby`]()
  + Core Ruby API
  + `RITEVM` a low-memory footprint virtual machine.
+ [`SDL3`](https://github.com/libsdl-org/SDL/tree/release-3.4.x)
  + Cross-Platform Hardware Abstraction API
  + Multimedia API
+ [`SDL3_mixer`](https://github.com/libsdl-org/SDL_mixer/tree/release-3.2.x)
  + An extension of the Audio API in `SDL3`. This implements mixing functionality(i.e. playback, fades, etc.)
+ [`PhysFS`](https://github.com/icculus/physfs/tree/stable-3.2)
  + Archive Format Filesystem Abstraction API

### Setting Things Up On Windows

Windows is not a Unix-like system so unlike MacOS an entire Linux-compatibility layer will be needed.
[MSYS2](https://www.msys2.org/) is the best in the game! Once you have that set up, you're gonna want to focus on
using the MINGW64 environment, this includes packages good for native Windows development.

### Setting Things Up On MacOS

MacOS is already Unix-like, but in-order to develop anything you'll need
[X Code](https://developer.apple.com/xcode/resources/).
Once you have the X Code utilities set up you can follow the rest of this guide with ease. I also recommend getting the
[Homebrew](https://brew.sh/) package manager for installing packages.

### Getting Base Development Tools

Install Git from a package manager:

Arch Based Systems:
```sh
pacman -Sy git cmake base-devel
```

Debian Based Systems:
```sh
apt install build-essential pkg-config
```

### Setup Safe Install Path

Typically most projects are configured to install to `/usr/local`, but this requires superuser/root access. We want to steer
clear of that for now. Instead, we want to setup our environment to a user specific install path. Include this in your
`.bashrc` or your `.zshrc`(if your use zsh as your shell.) 

```sh
# This will append this user's bin path to system's list of bin paths to find the command.
export PATH=$PATH:$HOME/.local/bin

# This will append this user's pkgconfig path so that pkg-config can find package configurations.
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig"
```

### Getting Ruby

We'll get the latest stable version of Ruby and build it from [`source`](https://www.ruby-lang.org/en/downloads/):

Configure the system. Here set the install prefix to `$HOME/.local` to the user's local directory:
```sh
./configure --prefix=$HOME/.local
```

Run the build command:
```sh
make
```

Run the install command:
```sh
make install
```

Check if its installed:
```sh
ruby -v
```

Run the Cleanup command:
```sh
make clean
``` 

### Getting SDL3

Clone the `release-3.4.x` branch, The Platform relies on this version family. We only care about cloning that single branch
in this case:
```sh
git clone --branch release-3.4.x --single-branch https://github.com/libsdl-org/SDL.git
```

Change directories into the source's directory:
```sh
cd SDL
```

`cmake` is more complicated to run than the `configure` script Ruby used above, so we'll use this `Rakefile` to automate
the build instead. Copy and paste the code below into a file called `Rakefile`. This is will be used to build the next
dependencies as well:

```ruby
# General Documentation:    https://ruby.github.io/rake/
# Domain-Specific Language: https://ruby.github.io/rake/Rake/DSL.html

# TOOLS

TOOL              = 'cmake'

# Paths

BUILD_DIRNAME     = 'build'
SOURCE_DIRNAME    = '.'
PREFIX            = ENV['PREFIX'] || "#{Dir.home}/.local"

# Commands and Options

# This might something like: -D CMAKE_TOOLCHAIN_FILE=mingw64.cmake
TOOLCHAIN_PATH    = ENV['TOOLCHAIN_PATH'] || ''
CONFIGURE_OPTIONS = [
                      "-B #{BUILD_DIRNAME}",
                      "-S #{SOURCE_DIRNAME}",
                      "-D CMAKE_INSTALL_PREFIX=#{PREFIX}",
                      TOOLCHAIN_PATH,
                    ].join(' ')
BUILD_OPTIONS     = "--build #{BUILD_DIRNAME}"

INSTALL_OPTIONS   = "--install #{BUILD_DIRNAME} --prefix #{PREFIX}"
UNINSTALL_CMD     = 'make uninstall'
VERBOSE           = true

# Tasks

task :default => :all

desc 'Automate the configuration, building and installation processes'
task :all do
  %w(configure build install).each { |t| Rake::Task[t].invoke }
end

desc 'Automate the configure + generation process'
task :configure do
  sh "#{TOOL} #{CONFIGURE_OPTIONS}"
end

desc 'Automate the build process'
task :build do
  sh "#{TOOL} #{BUILD_OPTIONS}"
end

desc 'Automate the installation process'
task :install do
  sh "#{TOOL} #{INSTALL_OPTIONS}"
end

desc 'Automate the installation files removal process'
task :uninstall do
  FileUtils.cd(BUILD_DIRNAME, verbose: VERBOSE) { sh UNINSTALL_CMD }
end

desc 'Automate the removal of the build directory'
task :clean do
  FileUtils.rm_rf BUILD_DIRNAME, verbose: VERBOSE
end
```

To see the list of tasks run this command:
```sh
rake -T
```

Run configure, build, and install(to `$HOME/.local/`) commands:
```sh
rake
```

Run cleanup command:
```sh
rake clean
```

Exit this directory:
```sh
cd ..
```

### Getting SDL3_mixer

Clone the repository:
```sh
git clone --branch release-3.2.x --single-branch https://github.com/libsdl-org/SDL_mixer.git
```

Change directories into the source's directory:
```sh
cd SDL_mixer
```

Run configure, build, and install(to `$HOME/.local/`) commands:
```sh
rake
```

Run cleanup command:
```sh
rake clean
```

Exit this directory:
```sh
cd ..
```

### Getting Physfs

Clone the `stable-3.2` branch, The Platform relies on this version family. We only care about cloning that single branch in
this case:
```sh
git clone --branch stable-3.2 --single-branch https://github.com/icculus/physfs.git
```

Change into the directory:
```sh
cd physfs
```

Run configure, build, and install(to `$HOME/.local/`) commands:
```sh
rake
```

Run cleanup command:
```sh
rake clean
```

Exit this directory:
```sh
cd ..
```

### Getting platform-mruby

Clone the `stable` branch. We only care about cloning that single branch in this case:
```sh
git clone --branch stable --single-branch https://github.com/ralph-builds-exe/platform-mruby.git
```

Run configure, and build(to `$HOME/.local/`) commands:
```sh
rake
```

Run install(to `$HOME/.local/`) commands:
```sh
rake install
```

Run cleanup command:
```sh
rake clean
```

Exit this directory:
```sh
cd ..
```

### Getting The Platform

Clone the latest from the stable branch, or get the [latest release]():

Clone the latest:
```sh
git clone --branch stable --single-branch https://github.com/ralph-builds-exe/Platform.git
```

Run build silently:
```sh
rake -s
```

### Try it out

Add this line of code to the `Start.rb`
```ruby
Log.info 'Ok!'
```

then run the `platform` command:
```sh
./platform
```
