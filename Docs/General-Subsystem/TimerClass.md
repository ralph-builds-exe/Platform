*Document Written By: Ralph Desir*

## Timer Class

### Description

Represents Time Management Objects

### Ancestors

+ `Object`

### Constants

+ `ABSURD_FPS`
    + Kind: `Integer`

### Class Methods

+ [`Timer.wait`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition)
+ [`Timer.ticks`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-1)
+ [`Timer.counter`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-2)
+ [`Timer.frequency`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-3)
+ [`Timer.benchmark`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-4)
+ [`Timer.new`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-5)

### Instance Methods

+ [`timer.start`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-6)
+ [`timer.stop`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-7)
+ [`timer.pause`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-8)
+ [`timer.resume`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-9)
+ [`timer.ticks`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-1)
+ [`timer.average_fps`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-10)

### Properties

+ [`timer.counted_frames`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimerClass.md#definition-11)

---

### Definition

```ruby
Timer.wait milliseconds
```

### Return

`nil`

---

### Definition

#### Class Method

```ruby
Timer.ticks
```

Get the time elapsed since the program began, in milliseconds.

#### Instance Method

```ruby
timer.ticks
```

Get the time elapsed since the timer instance started began, in milliseconds.

### Return

`Integer`

---

### Definition

```ruby
Timer.counter
```

Get the current value of the high resolution counter.

### Return

`Integer`

---

### Definition

```ruby
Timer.frequency
```

Get the count per second of the high resolution counter.

### Return

`Integer`

---

### Definition

```ruby
Timer.benchmark do
  # Do Something...
end
```

Returns the time elapsed in seconds after running the code block.

### Return

`Integer`

---

### Definition

```ruby
Timer.new
```

Get an instance of the `Timer` object.

### Return

`Timer`

---

### Definition

```ruby
timer.start
```

### Return

`true` or `false`

---

### Definition

```ruby
timer.stop
```

### Return

`true` or `false`

---

### Definition

```ruby
timer.pause
```

### Return

`true` or `false`

---

### Definition

```ruby
timer.resume
```

### Return

`true` or `false`

---

### Definition

```ruby
timer.average_fps
```

Get the frames per second by counting the number of frames drawn. This method relies on tracking done by the
`counted_frames` property.

### Return

`Float`

---

### Definition

```ruby
timer.counted_frames
timer.counted_frames = val
```

This has to be used after `Renderer.draw` to calculate the result of `timer.average_fps`.

### Return

`Integer`
