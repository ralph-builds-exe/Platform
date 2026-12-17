*Document Written By: Ralph Desir*

## Mixer Module

### Description

Provides control over mixing methods some of these are made to be mixed-in with other audio related objects.

Mixer playback, and effects can be applied to multiple tracks. This is included with the `Sound` class, so these are applied
to the `Sound` class instance methods as well, or any other object that you choose to include `Mixer` in.

### Constants

+ `DEFAULT_FREQUENCY`
    + Kind: `Integer`
+ `DEFAULT_FORMAT`
    + Kind: `Integer`
+ `DEFAULT_CHANNELS`
    + Kind: `Integer`
+ `DEFAULT_VOLUME`
    + Kind: `Integer`
+ `COUNT_TRACKS`
    + Kind: `Integer`
+ `FORMAT_U8`
    + Kind: `Integer`
+ `FORMAT_S8`
    + Kind: `Integer`
+ `FORMAT_S16`
    + Kind: `Integer`
+ `FORMAT_S32`
    + Kind: `Integer`
+ `FORMAT_F32`
    + Kind: `Float`
+ `FORMAT_S16LE`
    + Kind: `Integer`
+ `FORMAT_S16BE`
    + Kind: `Integer`
+ `FORMAT_S32LE`
    + Kind: `Integer`
+ `FORMAT_S32BE`
    + Kind: `Integer`
+ `FORMAT_F32LE`
    + Kind: `Float`
+ `FORMAT_F32BE`
    + Kind: `Float`

### Methods

+ [`Mixer.reopen`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition)
+ [`Mixer.stop`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-1)
+ [`Mixer.fadeout`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-2)

### Instance Methods

+ [`reverse_stereo`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-3)
+ [`unset`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-4)
+ [`mono`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-5)
+ [`location`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-6)
+ [`pause`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-7)
+ [`resume`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-8)
+ [`stop`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-1)
+ [`paused?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-7)

### Properties

+ [`Mixer.volume`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md#definition-9)

---

### Definition

```ruby
Mixer.reopen channels=DEFAULT_CHANNELS, format=DEFAULT_FORMAT, freq=DEFAULT_FREQUENCY
```

At start up an audio device is started up with these default settings. To change them, they have to be reopened with this
method. This function will perform garbage collection, before closing the the previously opened device, and then re-opening
it.

### Return

`nil`

---

### Definition

#### Class Method

```ruby
Mixer.stop
```

Halts all audio on the global mixer.

#### Instance Method

```ruby
stop
```

Halts the audio on the specified `track`.

### Return

`nil`

---

### Definition

```ruby
Mixer.fadeout milliseconds
```

Perform Fade out on every track in the global mixer.

### Return

`nil`

---

### Definition

```ruby
reverse_stereo enable=true
```

Adds a mixing effect that swaps the stereo channels. You can disable this by setting `enable` to false.

### Return

`nil`

---

### Definition

```ruby
unset
```
Unregistered all mixing effects currently set.

### Return

`nil`

---

### Definition

```ruby
mono
```

A mixing effect that combines `2` channels into one. This can be unset by sending `unset`.

### Return

`nil`

---

### Definition

```ruby
location value
```

Using a `Location` object a position can be set to create 3D audio positioning effects, such as panning, distance, etc.

### Return

`Location`

---

### Definition

```ruby
pause
```

`paused?` can be used to see if the audio is paused.

### Return

`nil`

---

### Definition

```ruby
resume
```

### Return

`nil`

---

### Definition

```ruby
Mixer.volume
Mixer.volume = volume
```

The master volume control for all tracks on the global mixer.

### Return

`Float`
