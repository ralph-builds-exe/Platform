*Document Written By: Ralph Desir*

## FileUtils::Stat Module

File Status Utility Methods

### Methods

+ [`FileUtils::Stat.exist?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition)
+ [`FileUtils::Stat.file?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-1)
+ [`FileUtils::Stat.folder?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-2)
+ [`FileUtils::Stat.other?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-3)
+ [`FileUtils::Stat.size`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-4)
+ [`FileUtils::Stat.length`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-4)
+ [`FileUtils::Stat.create_time`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-5)
+ [`FileUtils::Stat.modify_time`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-6)
+ [`FileUtils::Stat.access_time`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsStatModule.md#definition-7)

---

### Definition

```ruby
FileUtils::Stat.exist? path
```

Get whether a file exists or not.

### Return

`true` or `false`

---

### Definition

```ruby
FileUtils::Stat.file? path
```

Get whether `path` is a regular file or not.

### Return

`true` or `false`

---

### Definition

```ruby
FileUtils::Stat.folder? path
```

Get whether `path` is a directory or not.

### Return

`true` or `false`

---

### Definition

```ruby
FileUtils::Stat.other? path
```

Get whether `path` is a special kind of file or not.

### Return

`true` or `false`

---

### Definition

```ruby
FileUtils::Stat.size   path
FileUtils::Stat.length path
```

Get the size of the specified file in bytes.

### Return

`Integer`

---

### Definition

```ruby
FileUtils::Stat.create_time path
```

The time returned is in nanoseconds.

### Return

`Integer`

---

### Definition

```ruby
FileUtils::Stat.modify_time path
```

The time returned is in nanoseconds.

### Return

`Integer`

---

### Definition

```ruby
FileUtils::Stat.access_time path
```

The time returned is in nanoseconds.

### Return

`Integer`
