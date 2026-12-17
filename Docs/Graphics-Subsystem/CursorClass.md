*Document Written By: Ralph Desir*

## Cursor Class

### Description

Represents The Mouse Cursor

### Ancestors

+ `Object`

### Constants

+ `DEFAULT`
    + Kind: `Integer`
+ `TEXT`
    + Kind: `Integer`
+ `WAIT`
    + Kind: `Integer`
+ `CROSSHAIR`
    + Kind: `Integer`
+ `PROGRESS`
    + Kind: `Integer`
+ `NWSE_RESIZE`
    + Kind: `Integer`
+ `EW_RESIZE`
    + Kind: `Integer`
+ `NS_RESIZE`
    + Kind: `Integer`
+ `MOVE`
    + Kind: `Integer`
+ `NOT_ALLOWED`
    + Kind: `Integer`
+ `POINTER`
    + Kind: `Integer`
+ `NW_RESIZE`
    + Kind: `Integer`
+ `N_RESIZE`
    + Kind: `Integer`
+ `NE_RESIZE`
    + Kind: `Integer`
+ `E_RESIZE`
    + Kind: `Integer`
+ `SE_RESIZE`
    + Kind: `Integer`
+ `S_RESIZE`
    + Kind: `Integer`
+ `SW_RESIZE`
    + Kind: `Integer`
+ `W_RESIZE`
    + Kind: `Integer`

### Class Methods

+ [`Cursor.new`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CursorClass.md#description-1)

### Instance Methods

+ [`cursor.show`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CursorClass.md#description-2)
+ [`cursor.hide`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CursorClass.md#description-3)
+ [`cursor.hidden?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CursorClass.md#description-3)

---

### Description

```ruby
Cursor.new cursor_type=DEFAULT, hot_x=0, hot_y=0, color_key: nil
```

Get an instance of the `Cursor` object. The `cursor_type` is either a cursor provided by the underlying system, or
a custom graphic that is specified by a path. The `hot_x` and `hot_y` arguments specify which pixel on a custom
graphical cursor, to treat as the mouse pointer. By the default the cursor is shown, but it can be hidden, by sending
`cursor.hide`. A `color_key` can be provided as a keyword argument to make the background color of the custom graphic
transparent.

### Return

`Cursor`

---

### Description

```ruby
cursor.show
```

This will make a hidden cursor visible.

### Return

`nil`

---

### Description

```ruby
cursor.hide
```

This will make a visible cursor invisible. If you want to see if the cursor is hidden send `cursor.hidden?`.

### Return

`nil`
