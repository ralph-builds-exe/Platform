*Document Written By: Ralph Desir*

## Event::Keyboard Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Constants

+ `KEY_Z`
    + Kind: `Integer`
+ `KEY_X`
    + Kind: `Integer`
+ `KEY_I`
    + Kind: `Integer`
+ `KEY_J`
    + Kind: `Integer`
+ `KEY_K`
    + Kind: `Integer`
+ `KEY_L`
    + Kind: `Integer`
+ `KEY_W`
    + Kind: `Integer`
+ `KEY_S`
    + Kind: `Integer`
+ `KEY_A`
    + Kind: `Integer`
+ `KEY_D`
    + Kind: `Integer`
+ `KEY_UP`
    + Kind: `Integer`
+ `KEY_DOWN`
    + Kind: `Integer`
+ `KEY_LEFT`
    + Kind: `Integer`
+ `KEY_RIGHT`
    + Kind: `Integer`
+ `KEY_C`
    + Kind: `Integer`
+ `KEY_V`
    + Kind: `Integer`
+ `KEY_SPACE`
    + Kind: `Integer`
+ `KEY_ENTER`
    + Kind: `Integer`
+ `KEY_E`
    + Kind: `Integer`
+ `KEY_F`
    + Kind: `Integer`
+ `KEY_Q`
    + Kind: `Integer`
+ `KEY_R`
    + Kind: `Integer`
+ `KEY_LCTRL`
    + Kind: `Integer`
+ `KEY_RCTRL`
    + Kind: `Integer`
+ `KEY_LSHIFT`
    + Kind: `Integer`
+ `KEY_RSHIFT`
    + Kind: `Integer`
+ `KEY_LALT`
    + Kind: `Integer`
+ `KEY_RALT`
    + Kind: `Integer`
+ `KEY_PAD_7`
    + Kind: `Integer`
+ `KEY_PAD_8`
    + Kind: `Integer`
+ `KEY_PAD_9`
    + Kind: `Integer`
+ `KEY_PAD_4`
    + Kind: `Integer`
+ `KEY_PAD_6`
    + Kind: `Integer`
+ `KEY_PAD_1`
    + Kind: `Integer`
+ `KEY_PAD_2`
    + Kind: `Integer`
+ `KEY_PAD_3`
    + Kind: `Integer`
+ `KEY_ESC`
    + Kind: `Integer`
+ `KEY_BACKSPACE`
    + Kind: `Integer`

### Methods

+ [`Event::Keyboard.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/KeyboardModule.md#definition)
+ [`Event::Keyboard.down?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/KeyboardModule.md#definition-1)
+ [`Event::Keyboard.repeat?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/KeyboardModule.md#definition-2)
+ [`Event::Keyboard.key`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/KeyboardModule.md#definition-3)

---

### Definition

```ruby
Event::Keyboard.timestamp
```

Get the timestamp in nanoseconds. 

### Return

`Integer`

---

### Definition

```ruby
Event::Keyboard.down?
```

Get whether a key is being `Event::STATE_PRESSED` or `Event::STATE_RELEASED`

### Return

`true` or `false`

---

### Definition

```ruby
Event::Keyboard.repeat?
```

Get whether a key is being held down or not.

### Return

`true` or `false`

---

### Definition

```ruby
Event::Keyboard.key
```

Get the current key.

[Key Types](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/KeyboardModule.md#constants)

### Return

`Integer`
