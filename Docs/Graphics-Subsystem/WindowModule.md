*Document Written By: Ralph Desir*

## Window Module

### Description

This module is part of the *Graphics Context*, it is the Window part(the `Renderer` being the other part). This module
internally wraps over `SDL_Window`, and is initialized internally and then passed to the *Native API* entry point(see 
[`Docs/Native.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Native.md) for more info):

```c
bool NativeEntryPoint(mrb_state *mrb, SDL_Window *window, SDL_Renderer *renderer, SDL_Event *event)
```

The `window`, pointer here is initialized internally and used by the `Window` module.

---

### Constants

+ `DEFAULT_WIDTH`
    + Kind: `Integer`
+ `DEFAULT_HEIGHT`
    + Kind: `Integer`

### Methods

+ [`Window.show`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition)
+ [`Window.hide`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-1)
+ [`Window.set_size`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-2)
+ [`Window.width`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-3)
+ [`Window.height`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-4)
+ [`Window.set_title`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-5)
+ [`Window.set_icon`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-6)
+ [`Window.set_fullscreen`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-7)
+ [`Window.hidden?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-1)
+ [`Window.fullscreen?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/WindowModule.md#definition-7)

---

### Definition

```ruby
Window.show
```

The window is hidden by default, in order to show the window, this must be sent.

### Return

`nil`

---

### Definition

```ruby
Window.hide
```

The window is hidden by default, and can be shown using `Window.show`. It can be hidden again using this method. If the window 
is hidden, you may not be able to get input, this depends on the specific events(such as keyboard or gamepad events) there are
potentially hundreds of events that could be occurring(including many new ones from newly invented devices), so you'd have to
test to see if your system event works while the window is hidden or not.

`Window.hidden?` can be used to see the status of `Window.hide`.

### Return

`nil`

---

### Definition

```ruby
Window.set_size width, height
```

By default the window size is `1280x720`, but the window can be resized with this method.

### Return

`nil`

---

### Definition

```ruby
Window.width
```

Get the current width of the window.

### Return

`Integer`

---

### Definition

```ruby
Window.height
```

Get the current height of the window.

### Return

`Integer`

---

### Definition

```ruby
Window.set_title title
```

Set the title to the window.

### Return

`nil`

---

### Definition

```ruby
Window.set_icon path
```

Set the icon for the window. This won't work the same way on all windowing systems. For instance the *Windows Operating
System* uses `.ico` files for icons, and some Wayland implementations may not support icons.

### Return

`nil`

---

### Definition

```ruby
Window.set_fullscreen value
```

Sets the underlying window to fullscreen.

`Window.fullscreen?` can be used to see the status of the fullscreen.

### Return

`true` or `false`

This returns the same value passed-in as an argument.
