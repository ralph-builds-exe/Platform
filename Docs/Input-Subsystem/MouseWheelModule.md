*Document Written By: Ralph Desir*

## Event:: Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Constants

+ `DIRECTION_NORMAL`
    + Kind: `Integer`
+ `DIRECTION_FLIPPED`
    + Kind: `Integer`

### Methods

+ [`Event::MouseWheel.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition)
+ [`Event::MouseWheel.which`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition-1)
+ [`Event::MouseWheel.direction`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition-2)
+ [`Event::MouseWheel.x`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition-3)
+ [`Event::MouseWheel.y`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition-4)
+ [`Event::MouseWheel.x_relative`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition-5)
+ [`Event::MouseWheel.y_relative`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#definition-6)

---

### Description

```ruby
Event::.timestamp
```

Get timestamp in nanoseconds.

### Return

`Integer`

---

### Description

```ruby
Event::MouseWheel.which
```

The mouse instance id in relative mode or `0`.

### Return

`Integer`

---

### Description

```ruby
Event::MouseWheel.direction
```

### Return

`Integer`

[Direction Types](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseWheelModule.md#constants)

---

### Description

```ruby
Event::MouseWheel.x
```

The amount scrolled horizontally, positive to the right and negative to the left.

### Return

`Integer`

---

### Description

```ruby
Event::MouseWheel.y
```

The amount scrolled vertically, positive away from the user and negative toward the user.

### Return

`Integer`

---

### Description

```ruby
Event::MouseWheel.x_relative
```

X coordinate, relative to window.

### Return

`Integer`

---

### Description

```ruby
Event::MouseWheel.y_relative
```

Y coordinate, relative to window.

### Return

`Integer`
