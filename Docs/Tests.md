*Document Written By: Ralph Desir*

# Tests

### Introduction

This is a framework for testing code written to run on *The Platform*. It has a *DSL(Domain-Specific Language)* for
easy and flexible testing. This is because tests should be oriented towards readbility, so that they can be reviewed easily.
In order to achieve this, the API used to write the tests needs to have a structure that encourages consistency where it
matters most and flexibility where it matters most, respectively. Where do these matter the most? Firstly, the primary
block interface was created to encourage consistency in individual sets of tests, they are centralized with locality:

```ruby
PATH_KERNEL = 'General/Kernel.rb'.freeze

# All tests related to constants are kept here.

send_test :found_at => PATH_KERNEL, :within_block => :constants? do
 # ...
end

# All tests related to methods are kept here.

send_test :found_at => PATH_KERNEL, :within_block => :methods? do
 # ...
end
```

The `send_test` block will send the tests `:found_at` the specified path, to the platform executable for assertion.
The `send_test` block does not have a name by default. `:within_block` gives it a name and informs the system where
a failure may have occured. Both of the values passed to the keyword arguments here(`:found_at`, `:within_block`)
are used when The Platform reports back a failure condition. A failure message may look something like this:

```
Runtime Error: found_at => General/Kernel.rb within_block => constants?: Constant "MAJO" not defined, :within => Kernel.
```

Secondly, the flexibility is in what is given to `send_test` and what goes inside the test block. Different programs
may have different testing requirements, so it's up to the developer to set that up. Are you unit testing? Are you
integration testing? Neither is enforced.

### Reference Documentation

#### How to use

```ruby
load_mrb 'Test.rb'
```

### Constants

+ `PASSING`
  + Value: `true`
+ `FAILURE`
  + Value: `false`
+ `SKIPPING`
  + Value: `true`

---

### Definition

```ruby
send_test found_at: '', within_block: nil do
end
```

Send tests to The Platform. By default it assumes a failure condition, so the `PASSING` constant should be
returned last after running all tests, unless the logic of your specific tests say otherwise.

### Return
`nil`

---

### Definition

```ruby
failure? status, message: ''
```

This will `raise` an exception unless its given a passing status. If it does fail, you can pass it a `message:` to
send to The Platform for error reporting.

The reason why `message:` is optional, is because a construct such as a class may already have set a `failure` message,
in such a case whatever error message is passed into `message:` will never be reached.

At the core of this is a method sent `failure(message)`, this logs the error and raises the exception, you can use
this in the case, that you have a special error condition that `failure?` doesn't handle. See the `Test.rb` script
for an example of this.

#### Example

```ruby
PATH_KERNEL = 'General/Kernel.rb'.freeze

MESSAGE_WRONG_KINDS = 'Constant is the wrong kind!'.freeze

def constant_kinds?
  EXECUTABLE_NAME.string?    &&
  ARGV.array?                &&
  MAJOR.string?              &&
  MINOR.string?              &&
  PATCH.string?              &&
  RELEASE_TYPE.string?       &&
  COPYRIGHT.string?          &&
  PLATFORM.string?           &&
  NATIVE_LOAD_COUNT_MAX.int?
end

send_test :found_at => PATH_KERNEL, :within_block => :constants? do

  failure? constant_kinds?, :message => MESSAGE_WRONG_KINDS

  PASSING
end
```

### Return
`true`

---

### Definition

```ruby
skip message, within_block: nil
```

Some test just have to skipped over for a time, so here you go! It just simply returns `true`, after logging a
`message`, effectively skipping the test since `send_test` recognizes a `true` value as `PASSING`. Optionaly,
you can supply the name of the block its being sent from with `:within_block`.

#### Example
```ruby
send_test :found_at => PATH_KERNEL, :within_block => :blink_leds? do
  skip 'The documentation website is down, skipping for now...', :within_block => :blink_leds?
end
```

### Return
`true`

---

### Definition

```ruby
recover? { }

# Or

recover? do
  # Useful for multiple expressions.
end
```

In some cases you may be expecting a condition to fail, and that failure is the expected behavior. For instance,
some objects in the *Game API* cannot be cloned, so an exception is raised. In that case, a "failure" is exactly
what we want, so we can just use this to recover.

An error message that was sent inside `recover?` will be cleared.

### Return
`true` or `false`

---

### Definition

```ruby
simulate_main_loop do
  # ...
end
```

Some tests need to be tested in a main loop, similar to how most games and other graphical applications use.
All code inside this block is run in-between `Renderer.refresh` and `Renderer.draw` and by default, the renderer
is vsync'd. This can be used even if the `Window` is hidden.

### Return
`true`

---

### Definition

```ruby
%w(MAJOR MINOR).constants_defined? :within => Kernel
```

The `Enumerable` module has been extended to support testing values in batch. The `constants_defined?` method
in all classes that include `Enumerable`(`Array`, `Hash`, etc.) It returns `true` if all of the constants
evaluate as `true`. If `false` an exception is raised and an error message it set.

The keyword argument `:within` tells `constants_defined?` which object to test against. It's `nil` by default.

### Return
`true`

---

```ruby
%w(absolute_path open_url).methods_defined? :within => Kernel
```

The `Enumerable` module has been extended to support testing values in batch. The `methods_defined?` method
in all classes that include `Enumerable`(`Array`, `Hash`, etc.) It returns `true` if all of the methods
evaluate as `true`. If `false` an exception is raised and an error message it set.

The keyword argument `:within` tells `methods_defined?` which object to test against. It's `nil` by default.

### Return
`true`

---

### Definition

```ruby
ture.bool?
777.int?
777.777.float?
'OK'.string?
[7 ,7 ,7].array?
{}.hash?
```

The `Object` has been extended with methods for testing common kinds of data types(ie. objects).

### Return
`true` or `false`

---

### Definition

```ruby
1.greater_than? 0
0.less_than?    1
```

The `Integer` class has been extended with these companion methods to the already available `eql?`.

### Return
`true` or `false`

---

### Definition

```ruby
Math.sin(0.523599).approx? 0.5
```

The `Float` class was extended to test with a comparison method for comparing the precise value of a decimal point
number. Optionally you can provide an `epsilon` to set the permitted difference between the two floating-point
values, by default it is `1e-6`. The default value of 1e-6 provides a reasonable tolerance for typical floating-point
precision errors without allowing significant differences between the compared values.

### Return
`true` or `false`
