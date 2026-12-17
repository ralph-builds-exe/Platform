*Document Written By: Ralph Desir*

## Event::MouseMotion Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Methods

+ [`Event::MouseMotion.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition)
+ [`Event::MouseMotion.which`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition-1)
+ [`Event::MouseMotion.button`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition-2)
+ [`Event::MouseMotion.x`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition-3)
+ [`Event::MouseMotion.y`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition-4)
+ [`Event::MouseMotion.x_relative`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition-5)
+ [`Event::MouseMotion.y_relative`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/MouseMotionModule.md#definition-6)

---

### Description

```ruby
Event::MouseMotion.timestamp
```

Get timestamp in nanoseconds.

### Return

`Integer`

---

### Description

```ruby
Event::MouseMotion.which
```

The mouse instance id in relative mode, or `0`.

### Return

`Integer`

---

### Description

```ruby
Event::MouseMotion.button
```

The current button state.

### Return

`Integer`

---

### Description

```ruby
Event::MouseMotion.x
```

X coordinate, relative to window.

### Return

`Integer`

---

### Description

```ruby
Event::MouseMotion.y
```

Y coordinate, relative to window.

### Return

`Integer`

---

### Description

```ruby
Event::MouseMotion.x_relative
```

The relative motion in the X direction.

### Return

`Integer`

---

### Description

```ruby
Event::MouseMotion.y_relative
```

The relative motion in the Y direction.

### Return

`Integer`
