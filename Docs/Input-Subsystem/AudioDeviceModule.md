*Document Written By: Ralph Desir*

## Event::AudioDevice Module

### Description

See [`Docs/Input-Subsystem/EventModule.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/EventModule.md).

### Methods

+ [`Event::AudioDevice.timestamp`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/AudioDeviceModule.md#definition)
+ [`Event::AudioDevice.which`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/AudioDeviceModule.mddefinition-1)
+ [`Event::AudioDevice.recording?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Input-Subsystem/AudioDeviceModule.md#definition-2)

---

### Definition

```ruby
Event::AudioDevice.timestamp
```

Get the timestamp in nanoseconds.

### Return

`Integer`

---

### Definition

```ruby
Event::AudioDevice.which
```

Get the unique id for which device the event was fetched from.

### Return

`Integer`

---

### Definition

```ruby
Event::AudioDevice.recording?
```

`false` if a playback device, `true` if a recording device.

### Return

`true` or `false`
