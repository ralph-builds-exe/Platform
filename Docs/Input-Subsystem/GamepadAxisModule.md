*Document Written By: Ralph Desir*

## Event::GamepadAxis Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Constants

+ `DEFAULT_DEADZONE`
    + Kind: `Integer`
+ `LEFTX`
    + Kind: `Integer`
+ `LEFTY`
    + Kind: `Integer`
+ `RIGHTX`
    + Kind: `Integer`
+ `RIGHTY`
    + Kind: `Integer`
+ `TRIGGER_LEFT`
    + Kind: `Integer`
+ `TRIGGER_RIGHT`
    + Kind: `Integer`

### Methods

+ [`Event::GamepadAxis.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadAxisModule.md#definition)
+ [`Event::GamepadAxis.which`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadAxisModule.md#definition-1)
+ [`Event::GamepadAxis.axis`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadAxisModule.md#definition-2)
+ [`Event::GamepadAxis.value`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadAxisModule.md#definition-3)

---

### Definition

```ruby
Event::GamepadAxis.timestamp
```

Get the timestamp in nanoseconds.

### Return

`Integer`

---

### Definition

```ruby
Event::GamepadAxis.which
```

Get the id of the device the current event is from.

### Return

`Integer`

---

### Definition

```ruby
Event::GamepadAxis.axis
```

### Return

`Integer`

This will return this list of values:

[Axis Types](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/GamepadAxisModule.md#constants)

---

### Definition

```ruby
Event::GamepadAxis.value
```

The axis value (range: `-32768` to `32767`)

### Return

`Integer`
