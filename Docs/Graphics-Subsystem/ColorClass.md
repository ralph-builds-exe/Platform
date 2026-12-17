*Document Written By: Ralph Desir*

### Description

A data structure representing the RGBA color values. Each value represent a single byte(`8`-bits) value, so it ranges between
`0-255`, if it goes over `255` it overflows back to `0`.

### Ancestors

+ `Object`

### Class Methods

+ [`Color.new`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ColorClass.md#definition)

### Properties

+ [`color.red`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ColorClass.md#definition-1)
+ [`color.green`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ColorClass.md#definition-2)
+ [`color.blue`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ColorClass.md#definition-3)
+ [`color.alpha`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ColorClass.md#definition-4)

---

### Definition

```ruby
Color.new r=255, g=255, b=255, a=255
```

Get a new instance of the `Color` object.

### Return

`Color`

---

### Definition
```ruby
color.r
color.r = value

# Or

color.red
color.red = value
```

### Return

`Integer`

---

### Definition
```ruby
color.g
color.g = value

# Or

color.green
color.green = value
```

### Return

`Integer`

---

### Definition
```ruby
color.b
color.b = value

# Or

color.blue
color.blue = value
```

### Return

`Integer`

---

### Definition
```ruby
color.a
color.a = value

# Or

color.alpha
color.alpha = value
```

### Return

`Integer`

