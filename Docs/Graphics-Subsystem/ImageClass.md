*Document Written By: Ralph Desir*

### Description

2D Renderering object for a whole(non-cliped) static texture.

### Ancestors

+ `Object`

### Class Methods

+ [`Image.new`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition)

### Instance Methods

+ [`image.update`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-1)
+ [`image.dest`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-2)
+ [`image.color`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-3)
+ [`image.center`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-4)

### Properties

+ [`image.angle`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-5)
+ [`image.flip`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-6)
+ [`image.blend`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md#definition-7)

---

### Definition

```ruby
Image.new path, color_key: nil
```

Get an instance of the `Image` object. Optionally a `color_key` can be provided as a keyword argument to make the background
color of an image transparent, this is useful for spritesheets that use a contrasting background color, that isn't the same
color at the window background. For example if the spritesheets uses a green background, then you set the `color_key` like
this: `Image.new path, color_key: Color.new 0, 255, 0`.

### Return

`Image`

---

### Definition

```ruby
image.update
```

Advance the image state. As a general rule this is done once per-frame.

### Return

`nil`

---

### Definition

```ruby
image.dest
```

Get the image's destination rect(i.e. where it gets drawn on the screen).

### Return

`Rect`

---

### Definition

```ruby
image.color
```

Get the image's RGBA values.

### Return

`Color`

---

### Definition

```ruby
image.center
```

Get a position located on the image itself.

Common Values:
| Point  | X  | Y  |
|---------|---------|---------|
| Top-left | 0 | 0 |
| Top-middle | w / 2 | 0 |
| Top-right | w | 0 |
| Middle-left | 0 | h / 2 |
| Middle-middle | w / 2 | h / 2 |
| Middle-right | w | h / 2 |
| Bottom-left | 0 | h |
| Bottom-middle | w / 2 | h |
| Bottom-right | w | h |

### Return

`Point`

---

### Definition

```ruby
image.angle
image.angle = value
```

Performs a rotations.

### Return

`Float`

---

### Definition

```ruby
image.flip
image.flip = value
```

Perform as flip transformation on the `Image`.

These are the values, they're pretty self-explanatory:

+ `Renderer::FLIP_NONE`
    + Kind: `Integer`
+ `Renderer::FLIP_HORZ`
    + Kind: `Integer`
+ `Renderer::FLIP_VERT`
    + Kind: `Integer`

### Return

`Integer`

---

### Definition

```ruby
image.blend
image.blend = value
```

Set the image's blend mode.

Here are the values used with this:

+ `Renderer::BLEND_NONE`
    + Kind: `Integer`
+ [`Renderer::BLEND_ALPHA`]()
    + Kind: `Integer`
+ [`Renderer::BLEND_ADD`]()
    + Kind: `Integer`
+ [`Renderer::BLEND_MULTIPLY`]()
    + Kind: `Integer`

### Return

`Integer`
