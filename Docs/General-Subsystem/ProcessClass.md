*Document Written By: Ralph Desir*

## Process Class

### Description

Represents System Processes

### Ancestors

+ `Object`

### Class Methods

+ [`Process.open`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition)

### Instance Methods

+ [`process.close`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition-1)
+ [`process.closed?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition-1)
+ [`process.read`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition-2)
+ [`process.wait`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition-3)
+ [`process.end`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition-4)
+ [`process.exit_code`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/ProcessClass.md#definition-5)

---

### Definition

```ruby
Process.open cmd, io: false

# Or

Process.open cmd, io: false do |process|
end
```

### Without block

Get an instance of the `Process` object. This launches a new process. Optionally `io` can be set to `true` to get I/O piping.
This must be closed when no longer needed, because a process is a system resource. Send `process.closed?` to check if it was
closed.

### With block

If you use this with a block, then the `Process` is closed automatically. An `Object` is returned.

*Example: with io piping*

```ruby
# Open with I/O Piping
Process.open cmd, io: true do |process|
  Log.info process.read # Outputs whatever the process returns to Log.
end # Closed automatically.
```

### Return (Without block)

`Process`

### Return (With block)

`Object`

---

### Definition

```ruby
process.close
```

Releases the allocated resource back to the system. To check if it was closed, send `process.closed?`.

### Return

`nil`

---

### Definition

```ruby
process.read
```

Get all available output from the process. This only works if `io` was set to `true` when opening the process.
This method sets exit code, that can be retrieved by sending `process.exit_code`.

### Return

`String`

---

### Definition

```ruby
process.wait block=true
```

Waits for the process to exit. By default `block` is set to `true`, this means it will block until the process exits.
This method sets exit code, that can be retrieved by sending `process.exit_code`.

### Return

`nil`

---

### Definition

```ruby
process.end force=true
```

Terminates the process. By default the termination is forced.

### Return

`nil`

---

### Definition

```ruby
process.exit_code
```

Returns the exit code of the process.

### Return

`Integer`
