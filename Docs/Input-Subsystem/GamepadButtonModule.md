*Document Written By: Ralph Desir*

## Event::GamepadButton Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Constants

+ `S`
    + Kind: `Integer`
+ `E`
    + Kind: `Integer`
+ `W`
    + Kind: `Integer`
+ `N`
    + Kind: `Integer`
+ `BACK`
    + Kind: `Integer`
+ `GUIDE`
    + Kind: `Integer`
+ `START`
    + Kind: `Integer`
+ `LEFT_STICK`
    + Kind: `Integer`
+ `RIGHT_STICK`
    + Kind: `Integer`
+ `L1`
    + Kind: `Integer`
+ `R1`
    + Kind: `Integer`
+ `UP`
    + Kind: `Integer`
+ `DOWN`
    + Kind: `Integer`
+ `LEFT`
    + Kind: `Integer`
+ `RIGHT`
    + Kind: `Integer`

### Methods

+ [`Event::GamepadButton.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadButtonModule.md#definition)
+ [`Event::GamepadButton.which`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadButtonModule.md#definition-1)
+ [`Event::GamepadButton.button`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadButtonModule.md#definition-2)
+ [`Event::GamepadButton.down?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadButtonModule.md#definition-3)

---

### Definition

```ruby
Event::GamepadButton.timestamp
```

Get a timestamp in nanoseconds.

### Return

`Integer`

---

### Definition

```ruby
Event::GamepadButton.which
```

Get the id of the current button event.

### Return

`Integer`

---

### Definition

```ruby
Event::GamepadButton.button
```

Get the current button.

### Return

`Integer`

This will return this list of values:

[Button Types](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadButtonModule.md#constants)

---

### Definitions

```ruby
Event::GamepadButton.down?
```

Get whether the button is down or not. These are represented with `Event::STATE_PRESSED` and `Event::STATE_RELEASED`.

### Return

`true` or `false`
