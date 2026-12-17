*Document Written By: Ralph Desir*

## File Class

### Description

The `File` object is part of Ruby's Core API, but this is a complete re-implementation so that the underlying virtual
filesystem can be swapped out(See the *Filesystem* section in the [`Docs/Native.md`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Native.md#filesystem)). An example of this is, that when
the `PLATFORM_PHYSFS_ARCHIVE` is set, that archive is mounted and its virtual file system is used instead. Standard
implementations of `File` don't do this, and usually target system calls.

### Ancestors

+ `Object`

### Constants

+ `MODE_READ`
    + Kind: `Integer`
+ `MODE_WRITE`
    + Kind: `Integer`
+ `MODE_APPEND`
    + Kind: `Integer`
+ `FROM_START`
    + Kind: `Integer`
+ `FROM_CURRENT`
    + Kind: `Integer`
+ `FROM_END`
    + Kind: `Integer`

### Class Methods

+ [`File.archive?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition)
+ [`File.set_write_directory`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-1)
+ [`File.open`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-2)

### Instance Methods

+ [`file.close`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-3)
+ [`file.closed?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-3)
+ [`file.size`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-4)
+ [`file.length`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-4)
+ [`file.read`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-5)
+ [`file.write`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-6)
+ [`file.flush`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-7)
+ [`file.move_to`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-8)
+ [`file.position`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileClass.md#definition-9)

---

### Definition

```ruby
File.archive?
```

Get whether The Platform executable is in archive mode and is using an abstract filesystem.

### Return

`true` or `false`

---

### Definition

```ruby
File.set_write_directory path
```

Useful only when on an archive. Some archives don't implement a `write` method, so it falls back on the system's
underlying `write`. So this specifys the `path` to write to.

### Return

`nil`

---

### Definition

```ruby
File.open path, mode

# Or with a block.

File.open path, mode do |file|
end
```

### Without block

Get an instance of the `File` object. The resource this allocates belongs to the system and needs to be returned; to do this
send the `file.close`. Send `file.closed?` to check if the `File` is closed.

### With block

The `File.open` method can also be given a block and in that case, it closes automatically when the block ends.
An `Object` is returned.


These are the constants that are used with `File.open`:

+ `File::MODE_READ`
    + Kind: `Integer`
+ `File::MODE_WRITE`
    + Kind: `Integer`
+ `File::MODE_APPEND`
    + Kind: `Integer`

### Return (without block)

`File`

### Return (with block)

`Object`

---

### Definition

```ruby
file.close
```

Release the file resource back to the underlying system. To check if it was closed, send `file.closed?`.

### Return

`nil`

---

### Definition

```ruby
file.size
file.length
```

Get the size of the file in bytes.

### Return

`Integer`

---

### Definition

```ruby
file.read size=file.size
```

Files are read byte-by-byte. Each byte read advances your current position (offset) within the file. To re-read previously
read data, you must either reopen the file or use `file.move_to` to change your position within the file stream.

The argument `size` is the Number of bytes to read. Reads everything by default.

If you want to read specific binary values from a file, you can use the following methods:

+ `file.read_8`
+ `file.read_16_be`
+ `file.read_16_le`
+ `file.read_32_be`
+ `file.read_32_le`
+ `file.read_64_be`
+ `file.read_64_le`

These methods are useful when working with binary file formats such as WAV, PNG, or executable files. Instead of manually
reading raw bytes and combining them yourself, these methods automatically interpret the data as `8`-bit, `16`-bit, `32`-bit,
or `64`-bit integers.

The *_be* and *_le* suffixes stand for big-endian and little-endian:

+ **Big-endian** stores the most-significant byte first
+ **Little-endian** stores the least-significant byte first

For example, the 16-bit hexadecimal value:

`0x1234`

would be stored as:

```txt
Big-endian:    12 34
Little-endian: 34 12
```

Different file formats, network protocols, and computer architectures may use different byte orders, so it is important to read data using the correct endianness.

Most modern desktop PCs, mobile devices, and ARM/x86 systems use little-endian byte order internally. Network protocols traditionally use big-endian byte order, often called network byte order.

### Return

`String`

---

### Definition

```ruby
file.write str, size=file.size
```

Files are written byte-by-byte. Each byte written advances your current position (offset) within the file.

The argument `size` is the Number of bytes to write. Writes the whole `str` by default.

If you want to write specific binary values from a file, you can use the following methods:

+ `file.write_8 value`
+ `file.write_16_be value`
+ `file.write_16_le value`
+ `file.write_32_be value`
+ `file.write_32_le value`
+ `file.write_64_be value`
+ `file.write_64_le value`

These methods are useful when working with binary file formats such as WAV, PNG, or executable files. Instead of manually
writing raw bytes and combining them yourself, these methods automatically write the data as 8-bit, 16-bit, 32-bit, or
64-bit integers.

The *_be* and *_le* suffixes stand for big-endian and little-endian:

+ **Big-endian** stores the most-significant byte first
+ **Little-endian** stores the least-significant byte first

For example, the 16-bit hexadecimal value:

`0x1234`

would be stored as:

```txt
Big-endian:    12 34
Little-endian: 34 12
```

Different file formats, network protocols, and computer architectures may use different byte orders, so it is important to
read data using the correct endianness.

Most modern desktop PCs, mobile devices, and ARM/x86 systems use little-endian byte order internally. Network protocols
traditionally use big-endian byte order, often called network byte order.

The `value` argument here is an `Integer`, since you're writing binary data with those methods.

### Return

`Integer`

The number of byte written is returned.

---

### Definition

```ruby
file.flush
```

Immediately write to the stream. Normally this isn't necessary but if the *io* stream is a pipe or socket it guarantees
that any pending data is sent.

### Return

`nil`

---

### Definition

```ruby
file.move_to offset, from
```

File's are read or written byte-by-byte, you can position yourself in the file by specifying a desired `offset`, `from`
which to move to.

The `from` argument is one of these values:

+ `Fie::FROM_START`
    + Kind: `Integer`
+ `Fie::FROM_CURRENT`
    + Kind: `Integer`
+ `Fie::FROM_END`
    + Kind: `Integer`

You can get the position afterwards with the `file.position` method.

### Return

`nil`

---

### Definition

```ruby
file.position
```

Get the current position in the file in bytes.

### Return

`Integer`
