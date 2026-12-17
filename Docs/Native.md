*Document Written By: Ralph Desir*

### Native API

The Native API is entirely in header files and depends on **SDL3**, **SDL3_mixer**, **physfs**, and **platform-mruby**.

### Entry and Exit Points

You can set things up however you like, I recommend looking at how the The Native API is used in the *TTFont* demo
project: [TTFont Demo]()

When `load_native` is used to load a native extension, it looks for two functions: `NativeEntryPoint` and
`NativeExitPoint`. The former is called by `load_native` and the latter is called before the program exits,
it's called once for each call to `load_native`.

```c
bool NativeEntryPoint(mrb_state *mrb, SDL_Window *window, SDL_Renderer *renderer, SDL_Event *event)
```
- params:
  - `mrb`
    - This holds the state of the `mrb` instance that, The Platform executable opens.
  - `window`
    - This holds the instance of the internal window pointer used by the `Window` module.
  - `renderer`
    - This holds the instance of the internal `renderer` pointer used by the `Renderer` module.
  - `event`
    - This holds the instance of the internal event pointer used by the `Event` module.

Return: `true` or `false`

If `NativeEntryPoint()` returns `false`, The Platform handles the error and exits.
See [`Docs/Internals.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Internal.md) and check the *Basic Structure* section for details on how The Platform exits.

***DO NOT FREE ANY OF THESE POINTERS! THEY BELONG TO THE PLATFORM!!!!***

```c
void NativeExitPoint(mrb_state *mrb)
```
- params:
  - `mrb`
    - This holds the state of the `mrb` instance that, The Platform executable opens.

### Understanding the Internals

It's helpful for any NDK developers to understand The Platform's internals, so check out [`Docs/Internals.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Internal.md).

### Reference Documentation

---

#### Primer

Something to keep in mind while using the Native API is that, you are essentially connecting two worlds. The world of
C and the world of Ruby. You will be taking Ruby types and values, and converting them to C types and values and then
passing them to C functions to be processed. You will also be managing the memory models of the individual C libraries
and Ruby's GC. The C libraries that The Platform is dependent on, `sdl3`, `sdl3-mixer`, and `physfs` in
general have a conventional manual memory management model(i.e. `calloc` and `free`), since C is such a simple language
it doesn't enforce a specific way of managing memory, so some libraries may implement their own memory models. For
instance, `GLib`(a utility, data structure & algorithm library based on `GObject`, which adds an object system to C)
uses reference counting. This is important to keep in mind since you have to take the individual C library's memory
management model into account for how it deals with Ruby's GC!

With that being said, I think this serves as good preliminary information before getting started with the Native API.

*NOTE: SDL3 does actually use reference counting for some things optionally, but it isn't the primary way of
managing memory(at least publically).*

---

#### Headers File Descriptions

+ `Common.h`
  +  A header for frequently used identifiers.
+ `Static.h`
  + Macros for static analysis.
+ `Mrb.h`
  + Wrappers for common mruby procedures.
+ `Environment.h`
  + Defines procedures and macros related to The Platform's environment variables.
+ `Error.h`
  + Error Handling Functions
+ `File.h`
  + Abstract File System Management
+ `Memory.h`
  + Memory Management Interface
+ `Platform.h`
  + A file generated during the building process to get the correct platform.
+ `Native.h` 
  + This is the Master Header

This document will not cover each function and macro one at a time. Instead I will document broad categories in
sections, and list the macros and function prototypes that are related to them.

---

#### The Platform Metadata

```c
// Native.h

#define PLATFORM_MAJOR_VERSION "0"
#define PLATFORM_MINOR_VERSION "1"
#define PLATFORM_PATCH_VERSION "0"
#define PLATFORM_RELEASE_TYPE  "beta"
#define PLATFORM_COPYRIGHT     "MIT LICENSE - Copyright (c) 2026 Ralph Desir"

// Platform.h

#define PLATFORM_PLATFORM "x86_64-linux"

// Environment.h

#define PLATFORM_PHYSFS_ARCHIVE_NAME "PLATFORM_PHYSFS_ARCHIVE"
#define PLATFORM_START_PATH_NAME     "PLATFORM_START_PATH"
#define PLATFORM_NO_GRAPHICS_NAME    "PLATFORM_NO_GRAPHICS"
#define PLATFORM_NO_INPUTS_NAME      "PLATFORM_NO_INPUTS"
#define PLATFORM_NO_AUDIO_NAME       "PLATFORM_NO_AUDIO"

#define DEFAULT_START_PATH "Start.rb"
```

You can get the metadata of The Platform build with these set of macros.

#### Static Analysis

```c
// Common.h

#define PRIVATE         static
#define PUBLIC          extern
#define PLATFORM_INLINE static SDL_INLINE

// Static.h

#define UNUSED_ARGUMENT (void)
#define IGNORE_RETURN   (void)
```

These macros increase the readability of the code, not only for the reader but also for the tools. These tools can
include the compiler itself, with certain options or switches turned on or external static analysis tools. Static
analysis helps enforce correctness.

#### Process Exit Status

```c
// Error.h

#define PLATFORM_EXIT_SUCCESS 0
#define PLATFORM_EXIT_FAILURE 1
```

These macros exist, just in the case the compiler in question doesn't implement `EXIT_SUCCESS` and `EXIT_FAILURE`.

#### Error Setting Functions

```c
// Error.h

PLATFORM_INLINE void SetErrorPhysfs(void);
PLATFORM_INLINE void SetErrorMrbState(mrb_state *mrb);
```

These use SDL3's error handling functions(e.g. `SDL_SetError()`) to set errors from other libraries. As a general rule
every Native API extension should do the same. This is because SDL3 sets its own errors, but errors will occur in other
libaries, and The Platform raises exceptions using errors set by SDL3, unless you have a good reason you
should do the same.

#### Exception Handling

```c
// Error.h

PLATFORM_INLINE void RaiseTypeError(mrb_state *mrb);
PLATFORM_INLINE void RaiseRuntimeError(mrb_state *mrb);
PLATFORM_INLINE void RaiseError(mrb_state *mrb, struct RClass *c, const char *msg)
```

After errors are set, a variety of exception handling functions can be used to raise an exception.
The ones defined here are the ones used internally but there are other types of exceptions that
can be raised, you can use `RaiseError()` for one of those. See `Error.h` to see how that works.

#### Memory Management Types

```c
// Memory.h

typedef void   Buffer;
typedef size_t BufferSize;

typedef void *(*MallocBufferPhysfs)(PHYSFS_uint64);
typedef void *(*ReallocBufferPhysfs)(void *, PHYSFS_uint64);
```

These data types attempt to increase the readability of The Platform's internals and extension
code. Also, these data types set a unified standard interface for all extensions to conform to, in order to
create consistency. For instance: It's common for C libraries that implement their own memory allocation
functions, implement some form of `malloc` in the case of physfs(a Platform dependency) it implements `malloc`
and `realloc` in such a way that is incompatible with the SDL3 and mruby. So the types `MallocBufferPhysfs`
and `ReallocBufferPhysfs` were added for typecasting.

#### Memory Management Functions

```c
// Memory.h

PLATFORM_INLINE Buffer *MallocBuffer(BufferSize total_size);
PLATFORM_INLINE Buffer *CallocBuffer(BufferSize size, BufferSize type_size);
PLATFORM_INLINE Buffer *ReallocBuffer(Buffer *ptr, BufferSize total_size);
PLATFORM_INLINE void FreeBuffer(Buffer *buf);
```

These are wrappers over the standard C memory allocation functions, but these actually set an error if an
error occurs(an out of memory error in particular). The Platform prefers `CallocBuffer()` over
`MallocBuffer()` internally though, because it's more memory safe, but you can use what you want. Another
detail is that all of the libraries used internally depend of these functions, I did this to maintain consistency
by having only one allocator! So, calls to `mrb_calloc()` for instance, will be using `ReallocBuffer()` underneath
it all(mruby's GC likes to use `realloc` because Garbage Collection involves lots of reallocation.) Internally
I redefined mruby's memory allocations like this:

```c
void *mrb_basic_alloc_func(void *buf, size_t size) {
    if(size == 0) {
        FreeBuffer(buf);

        return NULL;
    }

    return ReallocBuffer(buf, size);
}
```

and `mrb_calloc()` calls [`mrb_basic_alloc_func()`](https://github.com/mruby/mruby/blob/master/src/gc.c)
internally.

#### GC Arena

```c
#define SAVE_ARENA(mrb, arena_index)    int arena_index = mrb_gc_arena_save(mrb)
#define RESTORE_ARENA(mrb, arena_index) mrb_gc_arena_restore(mrb, arena_index)
```

mruby has a memory management mechanism called the *GC Arena*. mruby manages memory automatically using its GC(
*Garbage Collector*). Most C libraries including the ones The Platform depend on, live outside of
that memory management model, so they have to be integrated. This is usually done in more explicit ways like
with the use of disposal functions like this example from the `Point` class implementation:

```c
// Disposal Function

PRIVATE
void point_dispose(mrb_state *mrb, Buffer *point) {
    mrb_free(mrb, point);
}

// Data Wrapper Structure

PRIVATE struct mrb_data_type point_data = { "Point", point_dispose };

// Point's initialize method implementation that sets the disposal method that the GC will use
// to free the memory, when it's no longer in use.

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    SDL_FPoint *point = NULL;
    mrb_float   x     = 0.0;
    mrb_float   y     = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "|ff", &x, &y);

    point = mrb_calloc(mrb, 1, sizeof(SDL_FPoint));

    point->x = x;
    point->y = y;

    DATA_PTR(self)  = point;
    DATA_TYPE(self) = &point_data;

    return self;
}
```

but there's a more implicit way that the GC manages memory in our extensions, and that's with the GC Arena!
You've probably heard of a *Stack Overflow* or a *Buffer Overflow*, an *Arena Overflow* is a similar
thing to those, but within the context of memory in mruby's GC! This can be caused by different things but
it's generally caused by temporary objects that are stored in local variables in C, that mruby's GC can't
automatically track. Large amounts of objects can accumulate and cause slow downs or crashes in the program.
To deal with such cases the macro `SAVE_ARENA()` stores the current GC Arena index before temporary Ruby objects
are created. As these objects are created, they are added to the GC Arena, which temporarily keeps references to
them so that the garbage collector recognizes them as reachable. Once you're finished with these objects,
`RESTORE_ARENA()` resets the arena to its previously saved index, removing those temporary references. This prevents
unnecessary accumulation of GC roots and allows objects that are no longer referenced elsewhere to become eligible
for garbage collection.

**So there are three things to remember here:**

1) **Saving:** Records the current arena position.
2) **Rooting:** Newly created objects are temporarily protected from premature collection because the arena holds
references to them.
3) **Restoring:** Removes those temporary roots, allowing the GC to reclaim objects that are no longer reachable elsewhere.

**When to use these macros:**

1) **Defining classes and modules:** When registering classes, modules, or methods during initialization, to
release temporary GC protections after registration.

2) **Creating temporary objects:** When creating Ruby objects in C that are only needed within a particular
scope or operation.

3) **Iterating over collections:** When processing collections that create temporary Ruby objects, restore
the arena after each iteration to prevent unnecessary accumulation.

4) **Managing memory pressure:** When performing operations that create many temporary objects, to avoid filling
the GC Arena with objects that are no longer needed.

**Example: 1) Defining classes and modules**
```c
PUBLIC
void DefinePointClass(mrb_state *mrb) {
    struct RClass *point = NULL;

    SAVE_ARENA(mrb, arena_index);

    point = mrb_define_class(mrb, "Point", mrb->object_class);
    SET_INSTANCE_TYPE(point);

    mrb_define_method(mrb, point, "initialize",      initialize,      MRB_ARGS_OPT(2));
    mrb_define_method(mrb, point, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, point, "x",               get_x,           MRB_ARGS_NONE());
    mrb_define_method(mrb, point, "y",               get_y,           MRB_ARGS_NONE());
    mrb_define_method(mrb, point, "x=",              set_x,           MRB_ARGS_REQ(1));
    mrb_define_method(mrb, point, "y=",              set_y,           MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
```

**Example: for 2, 3, & 4**
```c
PRIVATE
mrb_value self_entries(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value   path             = {0};
    mrb_value   pattern          = mrb_str_new_lit(mrb, "*");
    char      **internal_entries = NULL;
    int         count            = 0;
    mrb_value   external_entries = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S|S", &path, &pattern);

    internal_entries = EntriesFileUtils(mrb_str_to_cstr(mrb, path),
                                        mrb_str_to_cstr(mrb, pattern),
                                        &count);
    if(!internal_entries) {
        RaiseRuntimeError(mrb);
    }

    SAVE_ARENA(mrb, outer_arena_index);

    external_entries = mrb_ary_new_capa(mrb, count);

    for(int i = 0;i < count;++i) {
        SAVE_ARENA(mrb, inner_arena_index);

        mrb_ary_push(mrb, external_entries, mrb_str_new_cstr(mrb, internal_entries[i]));

        RESTORE_ARENA(mrb, inner_arena_index);
    }

    RESTORE_ARENA(mrb, outer_arena_index);

    FreeBuffer(internal_entries);

    return external_entries;
}
```

#### Type Safety

```c
PLATFORM_INLINE
void TypeCheckMrbObject(mrb_state  *mrb,
                        mrb_value   value_argument,
                        const char *name_expected,
                        const char *name_object);
```

This is for when you want to guard against using the wrong kind of `CData` object(a Ruby object that wraps
over a C Data Type(e.g. `SDL_Renderer`)). Here's an example of this being used:

**Example: Renderer.color(color) expects an instance of the Color object**
```c
PRIVATE
mrb_value self_set_color(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_color = {0};
    SDL_Color *internal_color = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "o", &external_color);

    // The first string is the name of the object(i.e. external_color)
    // The second string is the name of the thing that this is being called from. In this
    // case its the module and the method. If it's passed in the wrong kind of object, the
    // type error will read: "A Color object was expected for Renderer.color".
    TypeCheckMrbObject(mrb, external_color, "Color", "Renderer.color");

    internal_color = DATA_PTR(external_color);

    private_color.r = internal_color->r;
    private_color.g = internal_color->g;
    private_color.b = internal_color->b;
    private_color.a = internal_color->a;

    return external_color;
}
```

#### Getting and Setting Variables

```c
// Mrb.h

PLATFORM_INLINE mrb_value GetInstanceVariable(mrb_state *mrb, mrb_value self, const char *name);
PLATFORM_INLINE mrb_int   GetInstanceVariableInt(mrb_state *mrb, mrb_value self, const char *name);

PLATFORM_INLINE
void SetInstanceVariable(mrb_state  *mrb,
                         mrb_value   self,
                         const char *name,
                         mrb_value   object);

PLATFORM_INLINE mrb_value MrbObjDup(mrb_state *mrb, mrb_value original, const char *name);

PLATFORM_INLINE
mrb_value MrbObjNew(mrb_state       *mrb,
                    const char      *name,
                    mrb_int          argument_counter,
                    const mrb_value *argument_values);

#define SET_INSTANCE_TYPE(klass) MRB_SET_INSTANCE_TT(klass, MRB_TT_CDATA)
```

mruby's C API is very low-level and idiomatic, which means you'd have to do a lot more setup in order to
do something that seems simple like setting an instance variable. These functions get rid of the extra
steps for the most common cases in The Platform's internals.

In the case of `GetInstanceVariableInt()`, it has a lower-level counterpart called `GetInstanceVariable()`, 
`GetInstanceVariableInt()` uses `GetInstanceVariable()`, and you can too, if you want something like
`GetInstanceVariableFloat()`. `GetInstanceVariableFloat()` isn't implemented here because I only
implemented what I needed internally, but I'm just pointing out a subtle detail that you might want to
consider.

The `SET_INSTANCE_TYPE()` must be used whenever defining a `CData` wrapper(a Ruby object that wraps
over a C Data Type(e.g. `SDL_Renderer`)). It sets the instance type to CDATA, this metadata is important
so that your object can be properly identified later for some reason(e.g. type checking, logging, etc.)

**Example: This sets the Point object's instance type to CDATA because it's a wrapper around SDL_FPoint**
```c
PUBLIC
void DefinePointClass(mrb_state *mrb) {
    struct RClass *point = NULL;

    SAVE_ARENA(mrb, arena_index);

    point = mrb_define_class(mrb, "Point", mrb->object_class);
    SET_INSTANCE_TYPE(point);

    mrb_define_method(mrb, point, "initialize",      initialize,      MRB_ARGS_OPT(2));
    mrb_define_method(mrb, point, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, point, "x",               get_x,           MRB_ARGS_NONE());
    mrb_define_method(mrb, point, "y",               get_y,           MRB_ARGS_NONE());
    mrb_define_method(mrb, point, "x=",              set_x,           MRB_ARGS_REQ(1));
    mrb_define_method(mrb, point, "y=",              set_y,           MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
```

Okay, we need to discuss `MrbObjDup()`. For some reason the `clone` and `dup` methods rarely get discussed.
I had to learn about them the hard way, when my program was crashing because I was calling `clone` on an
object that didn't have an `initialize_copy` implementation.

So, whenever `clone` or `dup` are called they run a function called `initialize_copy`. In `initialize_copy`,
it is your job to create the copying of the C Struct, instance variables, and whatever else you want the
cloned or duplicated object to have. If for some reason you don't want to clone or dup an object, you
can simply raise and exception. If this isn't done your object can seg fault and crash. Here are a couple
of examples showing both:

**Example: Image's can be clone**
```c
PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {
    mrb_value  original = {0};
    Image     *source   = NULL;
    Image     *dest     = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "o", &original);

    source = DATA_PTR(original);
    dest   = mrb_calloc(mrb, 1, sizeof(Image));
    *dest  = *source;

    source->texture->refcount++;

    // These all call MrbObjDup(), internally.
    DupInstanceVariableDest  (mrb, original, copy);
    DupInstanceVariableCenter(mrb, original, copy);
    DupInstanceVariableColor (mrb, original, copy);

    DATA_PTR(copy)  = dest;
    DATA_TYPE(copy) = DATA_TYPE(original);

    return copy;
}
```

**Example: Camera's can't be cloned**
```c
PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {

    IGNORE_RETURN SDL_SetError("Camera cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}
```

### Filesystem

Most of `File.h` are function pointers, the same function pointers used internally for the `File` class.
The `File` class abstracts over either SDL3's `SDL_IOStream` or physfs' `PHYSFS_File`(if an archive is specified
with `PLATFORM_PHYSFS_ARCHIVE`) your native extension can do this if you need to.

Aside from that you have an enumerator that replaces the standard string based mode specification typically used
for specifying the mode of an opened file(e.g. "r", "w", "w+", "rb", etc.) The following are just easier to read
and less complex, because you don't really need every possible mode specification sequence:

```c
enum {
    FILE_MODE_READ,
    FILE_MODE_WRITE,
    FILE_MODE_APPEND,
};
```

And you have these types for better semantics:

```c
typedef void     File;
typedef Sint64   FileSize;
typedef SDL_Time FileTime;
```
