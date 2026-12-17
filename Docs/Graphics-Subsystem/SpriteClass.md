*Document Written By: Ralph Desir*

### Description

2D Rendering object for a clipped static texture.

### Ancestors

+ `Object`

### Description

The `Sprite` class is similar to the `Image` class. All of the documentation for `Image` class applies here. I'll only be
documenting where they differ here.

+ [`Image`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md)

### Class Methods

+ [`Sprite.new`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/SpriteClass.md#definition)

### Instance Methods

+ [`sprite.src`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/SpriteClass.md#definition-1)

---

### Definition

```ruby
Sprite.new horz, vert, image
```

Get an instance of the `Sprite` object.

*Example: Assume that the spritesheet here has 3 individual textures across, and 4 downward.*
```ruby
spritesheet = 'Actor.bmp'
horz        = 3
vert        = 4
image       = Image.new spritesheet
sprite      = Sprite.new horz, vert, image
```

### Return
`Sprite`

---

### Definition

```ruby
sprite.src
```

Get the sprite's source rect(i.e. the position of the specific sprite on the spritesheet).

### Return

`Rect`
