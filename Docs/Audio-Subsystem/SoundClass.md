*Document Written By: Ralph Desir*

## Sound Class

### Description

The `Sound` class represents audio that is loaded entirely into memory and can be played on multiple tracks.

A common pattern here is the `loops` is `0` by default. This means loop back zero times, in other words play this only one
time.

### Includes

+ [`Mixer`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md)

### Constants

+ `PLAY_ONCE`
    + Kind: `Integer`
+ `PLAY_INFINITE`
    + Kind: `Integer`

### Class Methods

+ [`Sound.new`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md#definition)

### Instance Methods

+ [`sound.play`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md#definition-1)
+ [`sound.fadein`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md#definition-2)
+ [`sound.fadeout`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md#definition-3)

### Properties

+ [`sound.track`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md#definition-4)
+ [`sound.volume`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md#definition-5)

---

### Definition

```ruby
Sound.new path, track=0
```

Get an instance of the `Sound` object. The `track` that this audio plays on can be specified, it's `0` by default.

### Return

`Sound`

---

### Definition

```ruby
sound.play loops=PLAY_ONCE
```

It can be played a number of times specified by `loops`. `sound.playing?` can be used to get whether the sound is playing or
not.

### Return

`nil`

---

### Definition

```ruby
sound.fadein loops=0, milliseconds=0
```

Same as play, except you can optionally set `milliseconds` to specify the number of milliseconds to perform the fade-in.

+ `loops`
    + The following constants can be used for convenience:
    + `Sound::PLAY_INFINITE`
    + `Sound::PLAY_ONCE`

### Return

`nil`

---

### Definition

```ruby
sound.fadeout milliseconds
```

Performs a fade-out for a specified number of `milliseconds`.

### Return

`nil`

---

### Definition

```ruby
sound.track
sound.track = value
```

Use to change the track the sound is placed on.

### Return

`Integer`

---

### Definition

```ruby
sound.volume
sound.volume = value
```

### Return

`Float`
