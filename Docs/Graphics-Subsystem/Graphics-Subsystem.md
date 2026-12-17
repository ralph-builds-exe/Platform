*Document Written By: Ralph Desir*

### Graphics Subsystem

The Graphics Subsystem defines the following classes and modules:

+ Modules
    + [`Window`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md)
    + [`Renderer`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RendererModule.md)
+ Classes
    + [`Point`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/PointClass.md)
    + [`Rect`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/RectClass.md)
    + [`Color`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ColorClass.md)
    + [`Image`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/ImageClass.md)
    + [`Sprite`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/SpriteClass.md)
    + [`Camera`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md)
    + [`Cursor`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CursorClass.md)

When the Graphics Subsystem is enabled, it defaults to a hidden window, and a renderer with vsync. The renderer is by default
in normal blend mode and uses alpha compositing, with an all black bottom layer.

When the Graphics Subsystem is enabled, it defaults to this configuration:

+ `Window`
  + Hidden
  + Resolution
    + `1280x720`

+ `Renderer`
  + vsync(Vertical Synchronization)
  + Black
  + Blend Mode
    + Normal(Alpha Compositing)

### Further Reading

---

+ [What is vsync?](https://en.wikipedia.org/wiki/Screen_tearing#Vertical_synchronization)
+ [What are blend modes?](https://en.wikipedia.org/wiki/Blend_modes)
