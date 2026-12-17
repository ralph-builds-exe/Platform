*Document Written By: Ralph Desir*

## Event Module

### Description

This module handles the Event Queue. This module internally wraps over `SDL_Event`, this pointer, is initialized internally
and then passed to the *Native API's* entry point:

```c
bool NativeEntryPoint(mrb_state *mrb, SDL_Window *window, SDL_Renderer *renderer, SDL_Event *event)
```

The `event` pointer here is initialized internally and used by the `Event` module.

### How Events work

Compared to the rest of The Platform API, this module and the modules within its namespace are low-level in comparison.
This is because `Event` is supposed to be as flexible as possible. It works just like eventing works on a typical system.
Events are received from drivers handling different inputs from a device of some kind, and they are put in a queue, and
that queue is, then polled. Each module that is under the `Event` namespace represents input from a different device(e.g.
`Event::Keyboard`). When for instance: `Event::KEY_DOWN` is polled, you can process the event's input via `Event::Keyboard`.

This isn't a full working example like what is normally presented in these documents, but here's a quick look at how the
`Event` module is normally used:

```ruby
while Event.fetching?
  case Event.type
  when Event::QUIT
    # Do something...
  when Event::KEY_DOWN
    # Do Something...
  end
end
```

To see a working abstraction of this module and its under-modules you can check out this script:
[`Mrblib/Input.rb`](https://github.com/ralph-builds-exe/Platform/blob/stable/Mrblib/Input.rb) This script implements the
`Input` module.

### Constants

+ `QUIT`
    + Kind: `Integer`
+ `KEY_DOWN`
    + Kind: `Integer`
+ `KEY_UP`
    + Kind: `Integer`
+ `STATE_PRESSED`
    + Kind: `true` or `false`
+ `STATE_RELEASED`
    + Kind: `true` or `false`
+ `GAMEPAD_BUTTON_DOWN`
    + Kind: `Integer`
+ `GAMEPAD_BUTTON_UP`
    + Kind: `Integer`
+ `GAMEPAD_AXIS_MOTION`
    + Kind: `Integer`
+ `GAMEPAD_REMOVED`
    + Kind: `Integer`
+ `GAMEPAD_ADDED`
    + Kind: `Integer`
+ `GAMEPAD_TOUCHPAD_DOWN`
    + Kind: `Integer`
+ `GAMEPAD_TOUCHPAD_MOTION`
    + Kind: `Integer`
+ `GAMEPAD_TOUCHPAD_UP`
    + Kind: `Integer`
+ `MOUSE_ADDED`
    + Kind: `Integer`
+ `MOUSE_REMOVED`
    + Kind: `Integer`
+ `MOUSE_BUTTON_DOWN`
    + Kind: `Integer`
+ `MOUSE_BUTTON_UP`
    + Kind: `Integer`
+ `MOUSE_MOTION`
    + Kind: `Integer`
+ `MOUSE_WHEEL`
    + Kind: `Integer`
+ `KEYBOARD_ADDED`
    + Kind: `Integer`
+ `KEYBOARD_REMOVED`
    + Kind: `Integer`
+ `AUDIO_DEVICE_ADDED`
    + Kind: `Integer`
+ `AUDIO_DEVICE_REMOVED`
    + Kind: `Integer`
+ `AUDIO_DEVICE_FORMAT_CHANGED`
    + Kind: `Integer`
+ `CAMERA_DEVICE_ADDED`
    + Kind: `Integer`
+ `CAMERA_DEVICE_REMOVED`
    + Kind: `Integer`
+ `CAMERA_DEVICE_APPROVED`
    + Kind: `Integer`
+ `CAMERA_DEVICE_DENIED`
    + Kind: `Integer`

### Methods

+ [`Event.fetching?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md#definition)
+ [`Event.type`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md#definition-1)

---

### Definition

```ruby
Event.fetching?
```

Poll the event queue. The events are received from other under modules. This is non-blocking.

### Return

`true` or `false`

---

### Definition

```ruby
Event.type
```

Get the current event off the queue.

### Return

`Integer`

[List of Event Types](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md#constants)
