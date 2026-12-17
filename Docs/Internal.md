*Document Written By: Ralph Desir*

### Introduction

Even though *The Platform* supports the loading of native runtime libraries, you can also just modify
The Platform itself. Some, may prefer this for whatever reason. In the interest of that, this document
will cover what you need to know in order to navigate the internals of The Platform!

### Basic Structure

The `Src/Main.c` file is the central file in the internals.

1) `InitInternal()` Initializes all internal state:
  + `InitEnvironment()` sets up all environment state(whether a subsystem is enabled or disabled.)
  + `InitGeneralSubsystem()` sets up the internal virtual filesystem(are we loading from an archive or directly on the
  hard disk?)
  + `InitGraphicsSubsystem()` sets up the graphics subsystem, by loading in all dynamic libraries needed for graphics
  and creating a hidden window and renderer.
  + `InitInputSubsystem()` sets up the input subsystem by loading all dynamic libraries needed to interact with input
 devices and other events.
 + `InitAudioSubsystem()` sets up the audio subsystem by loading all audio codecs needed for The Platform's
 audio APIs.
 + `InitMrbInstance()` Initializes the mruby state machine instance, used to operate the entire Platform.
2) Get all pointers initialized by `InitInternal()` so that they can be passed to the following procedures to define
and implement The Platform API.
3) If the subsystem is enabled, then it calls the subsystem's definition procedures.
4) `RunPlatform()` loads the entry point script(by default is `Start.rb`.)
 + Your whole program is defined in that script, as well as any other scripts it loads in.
 + Native runtime binaries can also be loaded in here to define parts of your program.
5) If any error occurs, The Platform stops and `HandleError()` is called to either pop up a message box or log an error
to standard output, if a window is unavailable.
6) `NativeUnload()` is called to release any native runtime binaries that were loaded in via `load_native`.
7) All memory and resources are freed using `QuitInternal()`.

I won't be documenting line-by-line, or function-by-function, but this should give you enough understanding to go
ahead and modify the internals.

### Conventions

There are some conventions that you may want to consider:

#### Prefixes `external_` and `internal_`

These prefixes are used distinguish variables used to connect mruby(i.e. external) types to C(i.e. internal) types.

Here's an example of the implementation of `File.new(path, mode)`:

```c
PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
   File      *file          = NULL;
   char      *internal_path = NULL;
   mrb_value  external_path = {0};
   mrb_int    mode          = 0;

   IGNORE_RETURN mrb_get_args(mrb, "Si", &external_path, &mode);

   internal_path = mrb_str_to_cstr(mrb, external_path);
   file          = OpenFile(internal_path, mode);
   if(!file) {
       RaiseRuntimeError(mrb);
   }

   DATA_PTR(self) = file;

   return self;
}
```

Here `path` externally is a [boxing type](https://en.wikipedia.org/wiki/Boxing_(computer_programming))(`mrb_value`)
which represents a generic Ruby object. Internally the C function `OpenFile()` uses a `char *`. Both can be called
a *path* so to distinguish them, the prefixes `external_` and `internal_` are used.

#### Prefix `private_`

Internally pointers to global types are passed around such as `SDL_Renderer` and `SDL_Window`. This prefix is used
to explicitly label the type of variable that is being used. When you see `private_`, then you know it's a
static/private variable.

#### Static Analysis

You might have noticed in the example in the above section: *"Prefixes `external_` and `internal_`"* that, the
`mrb_get_args()` function is preceeded by a macro called: `IGNORE_RETURN`. This is because `mrb_get_args()`
is returns the number of arguments retrieved. This can be useful in situations where the number of arguments varies,
but in this case that information isn't needed. In cases where you don't need or want to handle the error it's
good practice to make that explicit to both the reader and the compiler! Depending on the compiler and/or the
specified compiler switches/options the compiler might refuse to compile if you don't use macros like `IGNORE_RETURN`.
The following are the macros:

+ `IGNORE_RETURN`
+ `UNUSED_ARGUMENT`

##### Example: `UNUSED_ARGUMENT`
```c
PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->key.timestamp);
}
```

#### Native API

Virtually everything used in the internals is defined in the Native API, so it's helpful to have an understanding of
the Native API before modifying the internals. Please check out: [`Docs/Native.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Native.md).
