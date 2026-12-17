## Kernel Module

### Description

The `Kernel` module is part of Ruby's Core API, but its extended here to meet some common cases in game development.

---

### Constants

+ `EXECUTABLE_NAME`
  + Kind: `String`
+ `ARGV`
  + Kind: `Array`
+ `MAJOR`
  + Kind: `String`
+ `MINOR`
  + Kind: `String`
+ `PATCH`
  + Kind: `String`
+ `RELEASE_TYPE`
  + Kind: `String`
+ `COPYRIGHT`
  + Kind: `String`
+ `PLATFORM`
  + Kind: `String`
+ `NATIVE_LOAD_COUNT_MAX`
  + Kind: `Integer`

---

### Methods

+ [`assert_true`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/KernelModule.md#definition)
+ [`absolute_path`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/KernelModule.md#definition-1)
+ [`load_mrb`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/KernelModule.md#definition-2)
+ [`load_native`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/KernelModule.md#definition-3)
+ [`open_url`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/KernelModule.md#definition-4)
+ [`clear_error`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/KernelModule.md#definition-5)

---

### Definition

```ruby
assert_true label, value_a, value_b
```

Useful for testing assumptions about how code is supposed to work. This will probably be center of a custom testing framework.

### Return

`nil`

---

### Definition

```ruby
absolute_path relative_path
```

Get the full path of a given `relative_path`.

### Return

`String`

---

### Definition

```ruby
load_mrb path
```

This method loads a file at the given `path`. This file can either be a Ruby script *.rb* or mruby bytecode *.mrb*.

Internally the following happens when you load Ruby script:

1) File is read
2) Ruby Code is parsed
3) mruby bytecode is generated
4) Bytecode Executes

Both *2* and *3* are skipped if an *.mrb* is loaded in, since its also been pre-compiled. 

After loading, data stays in memory if there are any *live objects*, which are referenced by their roots(variables,
constants, etc.)

### Return

`nil`

---

### Definition

```ruby
load_native relative_path
```

Load native code from a runtime module(e.g. .so, .dll, etc.). For more info check out [`Docs/Native.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Native.md).

### Return

`nil`

---

### Definition

```ruby
open_url url
```

If your system supports this, it will open main browser specified on that system to open the site at the provided `url`.

### Return

`nil`

---

### Definition

```ruby
clear_error
```

This is useful for when you don't want an error popping up.

### Return

`nil`
