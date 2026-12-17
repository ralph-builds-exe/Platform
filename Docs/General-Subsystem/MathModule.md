*Document Written By: Ralph Desir*

### Description

The `Math` module is part of Ruby's core API, but this is a complete re-implementation based on SDL's math library.

This is done for better portability, because SDL can compile on systems without an underlying `libm`.

### Summary

| Math Category | Usage | Functions |
|--------------|---------------|-----------|
| Trigonometry | Movement direction, rotation, camera control, aiming, orbit systems, oscillation animation, AI vision cones | `Math.sin`, `Math.cos`, `Math.tan`, `Math.asin`, `Math.acos`, `Math.atan`, `Math.atan2` |
| Geometry & Spatial Math | Distance checks, collision detection, physics magnitude, proximity triggers, scaling | `Math.sqrt`, `Math.pow`, `Math.fabs`, `Math.abs` |
| Rounding & Quantization | Grid snapping, tile mapping, physics stability, UI alignment, voxel positioning, network state compression | `Math.ceil`, `Math.floor`, `Math.trunc`, `Math.round`, `Math.lround` |
| Modular Arithmetic | Looping animations, time cycles, angle wrapping, periodic systems, repeating patterns | `Math.fmod` |
| Exponential & Logarithmic | XP curves, stat scaling, economy balancing, AI weighting, procedural scaling, audio volume perception | `Math.exp`, `Math.log`, `Math.log10` |
| Arithmetic Utilities | Attribute scaling, damage formulas, procedural shaping, physics energy systems | `Math.pow` |
| Direction & Orientation | Target tracking, steering behaviors, camera look-at, turret rotation, directional combat | `Math.atan2` |

### Constants

```ruby
PI
```

`Return: Float`

```ruby
E
```

`Return: Float`

### Functions

```ruby
Math.acos(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.asin(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.atan(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.atan2(val1, val2)
```

+ `val1: Float`
+ `val2: Float`

`Return: Float`

```ruby
Math.ceil(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.cos(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.exp(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.fabs(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.floor(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.trunc(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.fmod(x, y)
```

+ `x: Float`
+ `y: Float`

`Return: Float`

```ruby
Math.log(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.log10(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.pow(x, y)
```

+ `x: Float`
+ `y: Float`

`Return: Float`

```ruby
Math.round(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.lround(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.sin(val)
```

+ `val: Float`

`Return: Float`

```ruby
Math.sqrt val
```

+ `val: Float`

`Return: Float`

```ruby
Math.tan val
```

+ `val: Float`

`Return: Float`

```ruby
Math.abs val
```

+ `val: Float`

`Return: Integer`
