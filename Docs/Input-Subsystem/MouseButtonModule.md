*Document Written By: Ralph Desir*

## Event::MouseButton Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Constants

+ `LEFT`
    + Kind: `Integer`
+ `MIDDLE`
    + Kind: `Integer`
+ `RIGHT`
    + Kind: `Integer`
+ `X1`
    + Kind: `Integer`
+ `X2`
    + Kind: `Integer`

### Methods

+ [`Event::MouseButton.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition)
+ [`Event::MouseButton.which`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition-1)
+ [`Event::MouseButton.button`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition-2)
+ [`Event::MouseButton.down?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition-3)
+ [`Event::MouseButton.clicks`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition-4)
+ [`Event::MouseButton.x`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition-5)
+ [`Event::MouseButton.y`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#definition-6)

---

### Definition

```ruby
Event::MouseButton.timestamp
```

Get a timestamp in nanoseconds.

### Return

`Integer`

---

### Definition

```ruby
Event::MouseButton.which
```

Get the id of the current button event.

### Return

`Integer`

---

### Definition

```ruby
Event::MouseButton.button
```

Get the current button.

### Return

`Integer`

This will return this list of values:

[Button Types](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseButtonModule.md#constants)

---

### Definitions

```ruby
Event::MouseButton.down?
```

Get whether the button is down or not. These are represented with `Event::STATE_PRESSED` and `Event::STATE_RELEASED`.

### Return

`true` or `false`

---

### Definition

```ruby
Event::MouseButton.clicks
```

Get the current number of clicks.

### Return

`Integer`

---

### Definition

```ruby
Event::MouseButton.x
```

### Return

`Float`

---

### Definition

```ruby
Event::MouseButton.y
```

### Return

`Float`
