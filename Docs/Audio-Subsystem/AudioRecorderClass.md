*Document Written By: Ralph Desir*

## AudioRecorder Class

### Description

Represents a recording device.

### Constants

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

### Class Methods

+ [`AudioRecorder.ids`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition)
+ [`AudioRecorder.name`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-1)
+ [`AudioRecorder.open`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-2)

### Instance Methods

+ [`recorder.close`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-3)
+ [`recorder.closed?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-3)
+ [`recorder.record`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-4)
+ [`recorder.name`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-1)

### Properties

+ [`recorder.volume`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md#definition-5)

---

### Definition

```ruby
AudioRecorder.ids
```

Get an `Array` of ids for each recording device installed or plugged in.

### Return

`Array`

---

### Definition

##### Class Method

```ruby
AudioRecorder.name id
```

##### Instance Method

```ruby
recorder.name
```

Get the name of the recording device.

### Return

`String`

---

### Definition

```ruby
AudioRecorder.open which, format=FORMAT_S16, channels=2, frequency=44100

# Or

AudioRecorder.open which, format=FORMAT_S16, channels=2, frequency=44100 do |recorder|
end
```

### Without block

Get a new instance of the `AudioRecorder` object. Recording device's are resources controlled by the underlying system, so
it isn't managed by The Platform's Garbage Collector, so you have to release it manually when you no longer need it by
sending the `recorder.close` method. To check if it is closed you can send the `recorder.closed?` method.

### With block

If `AudioRecorder.open` is sent with a block given, then `Object` is returned and the recorder is closed automatically.

### Return (without block)

`AudioRecorder`

### Return (with block)

`Object`

---

### Definition

```ruby
recorder.close
```

Release the resource back to the underlying system. To check if it was closed send `recorder.closed?`.

---

### Definition

```ruby
recorder.record
```

Get sound data. If there is not data, you get an empty `String`. As a general rule this should be sent once per frame.

### Return

`String`

---

### Definition

```ruby
recorder.volume
recorder.volume = value
```

### Return

`Float`
