*Document Written By: Ralph Desir*

## Renderer Module

### Description

This module is part of the *Graphics Context*, it is the Renderer part(the `Window` being the other part). This module
internally wraps over the `SDL_Renderer`, and is initialized internally and then passed to the *Native API* entry point(see 
[`Docs/Native.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Native.md) for more info):

```c
bool NativeEntryPoint(mrb_state *mrb, SDL_Window *window, SDL_Renderer *renderer, SDL_Event *event)
```

The `renderer`, pointer here is initialized internally and used by the `Renderer` module.

---

### How rendering works

Because computer programs execute one instruction at a time, a loop is needed to keep a program executing the same
instructions over and over again. Doing this keeps the game on the screen. To draw graphics to the window, we use a renderer.
The renderer talks to your PC or device's, graphics drivers, which talk to the graphics hardware(usually a graphics card).
The renderer performs buffering, and in the background it execute its instructions for transformations, blending, coloring,
etc. then presents the results to the screen, before the loop starts the process over again, with either the same, or updated
graphics. This is why all throughout this API you will see rendering objects such as `Image` have `update` methods, where
rendering operations are performed.

---

### Constants

+ `FLIP_NONE`
    + Kinds: `Integer`
+ `FLIP_HORZ`
    + Kinds: `Integer`
+ `FLIP_VERT`
    + Kinds: `Integer`
+ `BLEND_NONE`
    + Kinds: `Integer`
+ `BLEND_ALPHA`
    + Kinds: `Integer`
+ `BLEND_ADD`
    + Kinds: `Integer`
+ `BLEND_MULTIPLY`
    + Kinds: `Integer`
+ `PRESENTATION_DISABLED`
    + Kinds: `Integer`
+ `PRESENTATION_STRETCH`
    + Kinds: `Integer`
+ `PRESENTATION_LETTERBOX`
    + Kinds: `Integer`
+ `PRESENTATION_OVERSCAN`
    + Kinds: `Integer`
+ `PRESENTATION_INTEGER_SCALE`
    + Kinds: `Integer`

---

### Methods

+ [`Renderer.refresh`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition)
+ [`Renderer.draw`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-1)
+ [`Renderer.fill_rect`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-2)
+ [`Renderer.fill_point`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-3)
+ [`Renderer.fill_line`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-4)
+ [`Renderer.set_blend`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-5)
+ [`Renderer.set_color`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-6)
+ [`Renderer.set_vsync`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-7)
+ [`Renderer.vsync?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-7)
+ [`Renderer.name`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-8)
+ [`Renderer.max_size`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-9)
+ [`Renderer.set_viewport`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-10)
+ [`Renderer.save`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-11)
+ [`Renderer.set_pixel`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-12)
+ [`Renderer.take_screenshot`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-13)
+ [`Renderer.names`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-14)
+ [`Renderer.set_mode`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-15)
+ [`Renderer.dest`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md#definition-16)

---

### Definition

```ruby
Renderer.refresh
```

Advances the state of the renderer by clearing the current rendering target with the drawing color(black by default
`255, 255, 255, 255`).

### Return

`nil`

---

### Definition

```ruby
Renderer.draw
```

Presents the renderer with any rendering performed since the previous send. `Renderer.refresh` must be sent before this and
any rendering must be done in-between `Renderer.refresh` and `Renderer.draw`.

### Return

`nil`

---

### Definition

```ruby
Renderer.fill_rect rect, color
```

A rendering method for drawing a `rect` to the window. `color` is used to fill the `rect`.

### Return

`nil`

---

### Definition
```ruby
Renderer.fill_point point, color
```

Fill a pixel at a give coordinate with a color.

### Return

`nil`

---

### Definition

```ruby
Renderer.fill_line point_1, point_2, color
```

Fills a line with a given `color`.

### Return

`nil`

---

### Definition

```ruby
Renderer.set_blend blend
```

Set the renderer's blend mode. This effects how colors are mixed and thus how they're presented/drawn. Below are each of
the settings and what they do:

+ `Renderer::BLEND_NONE`
    + Kinds: `Integer`
+ `Renderer::BLEND_ALPHA`
    + Kinds: `Integer`
+ `Renderer::BLEND_ADD`
    + Kinds: `Integer`
+ `Renderer::BLEND_MULTIPLY`
    + Kinds: `Integer`

##### `Renderer::BLEND_ALPHA`

The normal blend mode. It draws rendering objects transparently by mixing their colors with the background based on their
alpha (opacity) value.

##### `Renderer::BLEND_ADD`

An additive blend mode. It brightens the rendering object by adding its colors to the background colors.
This is commonly used for glowing effects, fire, magic, light, and energy effects because bright colors become even brighter.

##### `Renderer::BLEND_MULTIPLY`

A multiply blend mode. It darkens the image by multiplying its colors with the background colors.
This is commonly used for shadows, shading, dark lighting, and tinting effects because colors become darker as they combine.

### Return

`Integer`

This returns the same value passed-in as an argument.

---

### Definition

```ruby
Renderer.set_color color
```

Set the color to the renderer. This usually sets the background color but it can color rects or other geometries the renderer
can draw, in-fact that's exactly what methods like: `Renderer.fill_rect`, `Renderer.fill_point`, and `Renderer.fill_line` are
doing in the internally. The color values range from `0-255`, totally `256` color values.

### Return

`Color`

This returns the same value passed-in as an argument.

---

### Definition

```ruby
Renderer.set_vsync value
```

Set whether the renderer should be using vsync or not. Vsync is used by default if you're using your computer has hardware
acceleration, which it does if it has a graphics card or integrated graphics.

`Renderer.vsync?` can be used to see the status of vsync.

### Return

`true` or `false`

This returns the same value passed-in as an argument.

---

### Definition

```ruby
Renderer.name
```

Get the name of the underlying renderer. some common ones are:

+ `'opengl'`
+ `'gpu'`
+ `'vulkan'`
+ `'direct3d'`

### Return

`String`

---

### Definition

```ruby
Renderer.max_size
```

Get the maximum size of a texture that can be rendered by the renderer.

### Return

`Integer`

---

### Definition

```ruby
Renderer.set_viewport rect
```

All renderings after each successive call to this method will only be draw within the bounds specified by `rect`. This can be
used to implement things like split screen for two-player games.

### Return

`nil`

---

### Definition

```ruby
Renderer.save path, rect=nil
```

By default this will save to a file specified by `path`, a screenshot of the whole window. A specific `rect` can be
specified optionally if you only want a portion of the window.

### Return

`nil`

---

### Definition

```ruby
Renderer.set_pixel point
```

Get the `Color` of the pixel at the specified coordinates.

### Return

`Color`

---

### Definition

```ruby
Renderer.take_screenshot dest
```

Get an `Image` object for of the contents of the "screen" or window, specified by `dest`.

### Return

`Image`

---

### Definition

```ruby
Renderer.names
```

Get an `Array` of names of built in 2D rendering drivers.

### Return

`Array`

---

### Definition

```ruby
Renderer.set_mode mode=Renderer::MODE_LETTERBOX, width=Window::DEFAULT_WIDTH, height=Window::DEFAULT_HEIGHT
```

This sets a *“virtual resolution”* for your program, letting you draw everything at a fixed size while The Platform automatically
scales and fits it correctly on different screen sizes and resolutions.

The mode can be one of these:

+ `Renderer::MODE_DISABLED`
    + Kind: `Integer`
+ `Renderer::MODE_STRETCH`
    + Kind: `Integer`
+ `Renderer::MODE_LETTERBOX`
    + Kind: `Integer`
+ `Renderer::MODE_OVERSCAN`
    + Kind: `Integer`
+ `Renderer::MODE_INTEGER_SCALE`
    + Kind: `Integer`

#### `Renderer::MODE_STRETCH`

The rendered content is stretched to the output resolution.

#### `Renderer::MODE_LETTERBOX`

The rendered content is fit to the largest dimension and the other dimension is letterboxed with the clear color.

#### `Renderer::MODE_OVERSCAN`

The rendered content is fit to the smallest dimension and the other dimension extends beyond the output bounds.

#### `Renderer::MODE_INTEGER_SCALE`

The rendered content is scaled up by integer multiples to fit the output resolution.

### Return

`nil`

---

### Definition

```ruby
Renderer.dest
```

Get the final virtual resolution `Rect` for rendering.

### Return

`Rect`
