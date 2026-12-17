*Document Written By: Ralph Desir*

# Rakefile

### Introduction

This file is used by the `rake` utility to perform task automation. You can see a list of these tasks by running the:
`rake -T` command from the terminal, but here's a list of them below:

```sh
rake build                     # Builds all source files
rake bytecode_array[filename]  # Compile a Ruby file into a byte array
rake bytecode_file[filename]   # Compile a Ruby file into a bytecode file
rake clean                     # Remove any temporary products
rake clobber                   # Remove any generated files
rake generate_file[path]       # Write a file based on templates for .h, .c, .rb, & .md
rake install                   # Moves install files to the install path
rake test[which]               # Run a specified set of tests
rake uninstall                 # Removes install files from the install path
```

The automation is written in rake's *DSL(Domain-Specific Language)* and an extension of that DSL made specifically for the
concerns of *The Platform*. What are those concerns? I want this project to reduce cognitive load as much as possible! There
should be very little getting in-between you reading the code and you understanding it. You shouldn't need to understand the
entire implementation to use the system, but when you do want or need to, it should be easy to understand each abstraction,
layer-by-layer. When code is easier to reason about, it is also easier to edit, modify, or imporve.

### Understanding The Task Automation System

I want this section to be read like this: *Here's how the system works. Here's why it works this way. Here's how you can
use it. If you want to understand more, here's where to look.*

The easiest examples are the `rake bytecode_file` and `rake bytecode_array` commands. These tasks compile *mruby* bytecode
into either a *bytecode array*(which can later be compiled with the C source code), or a *bytecode file*(which can be loaded
in just like a regular script with the `load_mrb` method). This can be done by calling it from the terminal like this
for example: `rake "bytecode_file[Integer.rb]"`. The method in the `Rakefile` that is run when this happens is:

```ruby
compile :bytecode_file, :to => DIRNAME_MRBLIB, :with_the_compiler => COMPILER_MRB
```

The `compile` method receives a symbol, `:bytecode_file`, identifying which method to invoke on the `Compile` module.
That method defines the underlying Rake task, followed by two keyword arguments(`:to` and `:with_the_compiler`) that
tell the compile method where to `compile` to, and with what to compile with.

It's easy to read that and understand what's going on and how it can be modified. If you wanted to do some further digging
you'd have to go into one of the files required at the top of the `Rakefile`: `'Tasks/tasks.rb'`. There you'll find that
there's another file required called `'compile.rb'` and in there you'll find:

```ruby
def compile(symbol, to: nil, with_the_compiler: nil)
  Compile.send(symbol, with_the_compiler, to) { yield if block_given? }
end
```

The `Compile` module is sent the symbol which, then runs the intended `rake` task.

```ruby
module Compile
  def self.bytecode_file(compiler, source)
    desc 'Compile a Ruby file into a bytecode file'
    task __method__, [:filename] do |task, args|
      filename = args[:filename]
      path     = "#{source}/#{filename}"

      sh("#{compiler} #{path}")

      yield if block_given?
    end
  end
end
```

If you want to learn more about rake and its DSL check out the following links:

+ [General Documentation](https://ruby.github.io/rake/)
+ [Domain-Specific Language](https://ruby.github.io/rake/Rake/DSL.html)

I hope this illustrates how this task automation system works, from here you should find it easier to dig deeper into
the other methods used here if you wish!

### Reference Documentation

+ `build`
+ `compile`
+ `install`
+ `test`
+ `generate_file`

---

```ruby
build the_executable: nil, with_the_compiler: nil
```

This automates the compiling and linking of all source files. This can include a bytecode array compiled from Ruby code.
If you want to have multiple builds, you can copy and paste the `build` spec in the `Rakefile` and modify it for the
other builds. For instance a cross-compilation build can be specified with a file called `Rakefile.mingw` and called
with: `rake --rakefile 'Rakefile.mingw'`.

This will also generate a header file called `Platform.h` for the *PlatformNDK*. `Platform.h` will have the platform
information of the system that, The Platform was compiled on. See `Tasks/write_platform.rb` for more info.

#### Example
```ruby

# Command Names

EXECUTABLE = 'platform'
COMPILER_C = 'cc'

# Paths

DIRNAME_SOURCE = 'Src'

# Flags

FLAGS_OPTIMIZATION = %w(-O2).join(' ')
FLAGS_WARNING      = %w(-Wall -Werror -Wextra).join(' ')
FLAGS_INCLUDE      = %W(-I #{DIRNAME_INCLUDE}).join(' ')
FLAGS_DEFINE       = %W(-D _GNU_SOURCE).join(' ')
PKGS               = %w(platform-mruby sdl3 physfs sdl3-mixer).join(' ')
SOURCES            = FileList["#{DIRNAME_SOURCE}/*.c"]

# Task Definitions

build :the_executable => EXECUTABLE, :with_the_compiler => COMPILER_C do |compiler|
  compiler.optimizations = FLAGS_OPTIMIZATION
  compiler.warnings      = FLAGS_WARNING
  compiler.includes      = FLAGS_INCLUDE
  compiler.defines       = FLAGS_DEFINE
  compiler.sources       = SOURCES
  compiler.pkgs          = PKGS
end
```

---

```ruby
compile symbol, to: nil, with_the_compiler: nil
```

This can output either an mruby bytecode file or bytecode array in a C source code file. If extra things need to be done
a block can be given to perform post-processing.

#### Example: Compiling a bytecode file
```ruby
compile :bytecode_file, :to => 'Mrblib', :with_the_compiler => 'platform-mrbc'
```

#### Example: Compiling bytecode array
```ruby

COMPILER_MRB    = 'platform-mrbc'
DIRNAME_INCLUDE = 'Include'
DIRNAME_MRBLIB  = 'Mrblib'

compile :bytecode_array, :to => DIRNAME_MRBLIB, :with_the_compiler => COMPILER_MRB do
  # "rake --silent" can silence output, so if we want verbose output, we can say the opposite.
  
  verbose = !task.application.options.silent

  # In this post processing stage, I move the generated C file that contains the bytecode array
  # to a Include directory where it will be included in the C sources to be compiled into the
  # final build output.

  move Dir["#{DIRNAME_MRBLIB}/*.c"].first, DIRNAME_INCLUDE, :verbose => verbose
end
```

---

```ruby
installer symbol, executable, to: nil
```

This method can perform either the `:install` or `:uninstall` tasks. These tasks mainly revolve around the `executable`,
but other files will likely be needed as a part of the installation process, a block can be used for that later post-
processing.

#### Example
```ruby
# Command Names

EXECUTABLE        = 'platform'

# Paths

DIRNAME_INCLUDE   = 'Include'
DIRNAME_NATIVE    = 'Native'
PATH_NATIVE       = "#{DIRNAME_INCLUDE}/#{DIRNAME_NATIVE}"
PREFIX            = "#{ENV['HOME']}/.local"
PREFIX_EXECUTABLE = "#{PREFIX}/bin"
PREFIX_INCLUDE    = "#{PREFIX}/include/PlatformNDK"

installer :install, EXECUTABLE, :to => PREFIX_EXECUTABLE do |task|
  verbose = !task.application.options.silent

  cp_r PATH_NATIVE, PREFIX_INCLUDE, verbose: verbose
end

installer :uninstall, EXECUTABLE, :to => PREFIX_EXECUTABLE do |task|
  verbose = !task.application.options.silent

  cd(PREFIX_INCLUDE, verbose: verbose) { rm_rf(DIRNAME_NATIVE, verbose: verbose) }
end
```

---

```ruby
test using: nil, compile_using: nil
```

This requires a block to specify the paths for each test. This method is used to automate one or more standardized
tests. The standardized unit tests are:

+ `general`      - Test the general subsystem.
+ `graphics`     - Test the graphics subsystem.
+ `inputs`       - Test the inputs subsystem.
+ `audio`        - Test the audio subsystem.
+ `environments` - Test if the environment variables work the way they're supposed to.

Each set of tests is just a project, they are in paths like `'Tests/Graphics'`, and are run with the platform,
executable. So there must be a `Start.rb` or some other entry point script. These tests are sort of freeform.
The subcategories don't denote whether the test contained in those paths are a unit test, integration test,
fuzz test, etc. The tests reflect the way that The Platform works, the different subsystems can work independently
of each other. If your program only needed the `audio` subsystem, then only testing the audio subsystem makes
more sense than testing all of them.

#### Example: This example tests two cases, graphics and inputs.
`require_relative 'Tasks/test.rb'`

```ruby
# Command Names

EXECUTABLE = 'platform'
COMPILER_C = 'cc'

# Flags

PKGS = %w(platform-mruby sdl3 physfs sdl3-mixer).join(' ')

# The path here is relative to where the testing scripts are, so '../../' for 'Tests/Graphics'.
# Each test should be a subdirectory of 'Tests'.
# The keyword arguments are all required, because some tests may use a compiler as part of the testing process.
test :using => "../../#{EXECUTABLE}", :compile_using => {c_compiler: COMPILER_C, :with_these_pkgs => PKGS} do |path|
  path.graphics = 'Tests/Graphics'
  path.inputs   = 'Tests/Inputs'
end
```

You need to install `rubyzip` because some tests require testing a zip archive, so run this command if you don't have
`rubyzip` installed: `bundle install`. You can run all tests like this: `rake test` or you can run selected tests, for
example: `rake "test[graphics]"`.

---

```ruby
generate_file
```

This defines a task that generates a file based on a set of templates that are defined internally. You have a few
filetypes: .h, .c, .rb, and .md.
