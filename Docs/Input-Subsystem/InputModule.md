*Document Written By: Ralph Desir*

## Input Module

### Description

Input Event Manager

This `Input` module handles Keyboard, Mouse and Gamepad events. It will automatically reopen any gamepad if it was unplugged.

### Methods

+ [`Input.update`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/InputModule.md#definition)
+ [`Input.quit?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/InputModule.md#definition-1)
+ [`Input.press?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/InputModule.md#definition-2)
+ [`Input.trigger?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/InputModule.md#definition-3)
+ [`Input.repeat?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/InputModule.md#definition-4)

---

### Description

```ruby
Input.update
```

Advances the state of the input manager. As a general rule, this should be sent once per-frame.

### Return

`nil`

---

### Description

```ruby
Input.quit?
```
Get whether the quitting event or the escape key is pressed. Below is the implementation:

```ruby
def self.update_quit
  case Event.type
  when Event::QUIT
    @quit = true
  when Event::KEY_DOWN
    @quit = Event::Keyboard.key.eql?(Event::Keyboard::KEY_ESC)
  end
end
```

### Return

`true` or `false`

---

### Description

```ruby
Input.press?   button
Input.trigger? button
Input.repeat?  button
```

`Input.press?` gets whether the specified `button` is currently being held down.

`Input.trigger?` gets whether the specified `button` was pressed.

`Input.repeat?` gets whether the specified `button` was pressed and continues to be held down.

Below are the symbols used to represent buttons:

#### Gamepad

+ `:gamepad_button_any`
+ `:gamepad_button_s`
+ `:gamepad_button_e`
+ `:gamepad_button_w`
+ `:gamepad_button_n`
+ `:gamepad_button_back`
+ `:gamepad_button_guide`
+ `:gamepad_button_start`
+ `:gamepad_button_l1`
+ `:gamepad_button_r1`
+ `:gamepad_button_up`
+ `:gamepad_button_down`
+ `:gamepad_button_left`
+ `:gamepad_button_right`
+ `:gamepad_button_left_stick`
+ `:gamepad_button_right_stick`

#### Keyboard

+ `:key_any`
+ `:key_z`
+ `:key_x`
+ `:key_i`
+ `:key_k`
+ `:key_j`
+ `:key_e`
+ `:key_f`
+ `:key_q`
+ `:key_c`
+ `:key_w`
+ `:key_s`
+ `:key_a`
+ `:key_d`
+ `:key_backspace`

#### Mouse

+ `:mouse_button_left`
+ `:mouse_button_middle`
+ `:mouse_button_right`
+ `:mouse_button_x1`
+ `:mouse_button_x2`

#### An excerpt from SDL3's docs on mouse input on touchscreen devices:

> Since many apps only care about basic mouse input, SDL offers a virtual mouse device for touch and pen input, which often
> can make a desktop application work on a touchscreen phone without any code changes.

In other words, these mouse inputs usually work on touchscreen devices.

### Return

`true` or `false`
