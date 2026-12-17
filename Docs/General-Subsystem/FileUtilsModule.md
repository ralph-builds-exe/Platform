*Document Written By: Ralph Desir*

## FileUtils Module

File Utility Methods

### Constants

+ `FOLDER_HOME`
    + Kind: `Integer`
+ `FOLDER_DESKTOP`
    + Kind: `Integer`
+ `FOLDER_DOCUMENTS`
    + Kind: `Integer`
+ `FOLDER_DOWNLOADS`
    + Kind: `Integer`
+ `FOLDER_MUSIC`
    + Kind: `Integer`
+ `FOLDER_PICTURES`
    + Kind: `Integer`
+ `FOLDER_PUBLICSHARE`
    + Kind: `Integer`
+ `FOLDER_SAVEDGAMES`
    + Kind: `Integer`
+ `FOLDER_SCREENSHOTS`
    + Kind: `Integer`
+ `FOLDER_TEMPLATES`
    + Kind: `Integer`
+ `FOLDER_VIDEOS`
    + Kind: `Integer`

---

### Methods

+ [`FileUtils.entries`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition)
+ [`FileUtils.copy`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-1)
+ [`FileUtils.make_folder`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-2)
+ [`FileUtils.base_path`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-3)
+ [`FileUtils.current_folder`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-4)
+ [`FileUtils.pref_path`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-5)
+ [`FileUtils.user_folder`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-6)
+ [`FileUtils.remove`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-7)
+ [`FileUtils.move`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-8)
+ [`FileUtils.rename_path`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-8)
+ [`FileUtils.touch`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/FileUtilsModule.md#definition-9)

---

### Definition

```ruby
FileUtils.entries path, pattern="*"
```

By default all entries in a given `path` are returned. A different `pattern` can be given instead(e.g. `"*.bmp"` if you
wanted only BMP image files.)

### Return

`Array`

---

### Definition

```ruby
FileUtils.copy src, dest
```

Creates a duplicate of the file specified in `src` to the file or folder specified in `dest`.

### Return

`nil`

---

### Definition

```ruby
FileUtils.make_folder path
```

Create a directory in the specified `path`.

### Return

`nil`

---

### Definition

```ruby
FileUtils.base_path
```

Get the directory where the application was run from.

### Return

`String`

---

### Definition

```ruby
FileUtils.current_folder
```

Get what the system believes is the "current working directory."

### Return

`String`

---

### Definition

```ruby
FileUtils.pref_path org, app
```

Get the user-and-app-specific path where files can be written.

### Return

`String`

---

### Definition

```ruby
FileUtils.user_folder dir
```

Finds the most suitable user directory for a specific purpose.

The `dir` can be one of these values:

+ `FileUtils::FOLDER_HOME`
    + Kind: `Integer`
+ `FileUtils::FOLDER_DESKTOP`
    + Kind: `Integer`
+ `FileUtils::FOLDER_DOCUMENTS`
    + Kind: `Integer`
+ `FileUtils::FOLDER_DOWNLOADS`
    + Kind: `Integer`
+ `FileUtils::FOLDER_MUSIC`
    + Kind: `Integer`
+ `FileUtils::FOLDER_PICTURES`
    + Kind: `Integer`
+ `FileUtils::FOLDER_PUBLICSHARE`
    + Kind: `Integer`
+ `FileUtils::FOLDER_SAVEDGAMES`
    + Kind: `Integer`
+ `FileUtils::FOLDER_SCREENSHOTS`
    + Kind: `Integer`
+ `FileUtils::FOLDER_TEMPLATES`
    + Kind: `Integer`
+ `FileUtils::FOLDER_VIDEOS`
    + Kind: `Integer`

### Return

`String`

---

### Definition

```ruby
FileUtils.remove path
```

Delete the file specified by the `path`.

### Return

`nil`

---

### Definition

```ruby
FileUtils.move   source, destination
FileUtils.rename source, destination
```

Move a file from `source` to `destination`, if the `source` filename is different from the `destination` filename then that name is changed.
If your intent is renaming instead of just simply moving, then you should prefer `FileUtils.rename`.

### Return

`nil`

---

### Definition

```ruby
FileUtils.touch path
```

Create a new blank regular file.

### Return

`nil`
