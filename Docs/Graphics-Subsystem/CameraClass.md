*Document Written By: Ralph Desir*

### Definition

A Rendering object for rendering frames of video from a camera device.

### Ancestors

+ `Object`

### Constants

+ `PERMISSION_DENIED`
    + Kind: `Integer`
+ `PERMISSION_PENDING`
    + Kind: `Integer`
+ `PERMISSION_APPROVED`
    + Kind: `Integer`
+ `POSITION_UNKNOWN`
    + Kind: `Integer`
+ `POSITION_FRONT`
    + Kind: `Integer`
+ `POSITION_BACK`
    + Kind: `Integer`

### Class Methods

+ [`Camera.ids`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-1)
+ [`Camera.open`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-2)
+ [`Camera.name`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-3)

### Instance Methods

+ [`camera.close`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-4)
+ [`camera.closed?`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-4)
+ [`camera.permission`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-5)
+ [`camera.position`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-6)
+ [`camera.save`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-7)
+ [`camera.name`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-3)
+ [`camera.update`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Graphics-Subsystem/CameraClass.md#definition-8)

---

### Definition

```ruby
Camera.ids
```

Get an `Array` of ids for each camera installed or plugged in.

### Return

`Array`

---

### Definition

```ruby
Camera.open which, dest

# Or

Camera.open which, dest do |camera|
end
```

### Without block

Get a new instance of the `Camera` object. Camera's are resources controlled by the underlying system, so it isn't managed by
The Platform's Garbage Collector, so you have to release it manually when you no longer need it by sending the `camera.close`
method. To check if it is closed you can send the `camera.closed?` method.

### With block

If a block is given, then the `Camera` is closed automatically, and `Object` is returned instead.

### Return (Without block)

`Camera`

### Return (With block)

`Object`

---

### Definition

##### Class Method
```ruby
Camera.name id
```

##### Instance Method

```ruby
camera.name
```

Get the name of the camera.

### Return

`String`

---

### Definition

```ruby
camera.close
```

Release the resource back to the underlying system. To check if it was closed send `camera.closed?`.

---

### Definition

```ruby
camera.permission
```

Get the permission state of the camera. This is form systems that require permissions in order to access the camera(e.g.
Android, iOS, etc.)

### Return
`Integer`

The return `Integer` will be one of these values:

+ `Camera::PERMISSION_DENIED`
    + Kind: `Integer`
+ `Camera::PERMISSION_PENDING`
    + Kind: `Integer`
+ `Camera::PERMISSION_APPROVED`
    + Kind: `Integer`

---

### Definition

```ruby
camera.position
```

Get the position that the camera is facing.

### Return

`Integer`

These are the values returned:
+ `Camera::POSITION_UNKNOWN`
    + Kind: `Integer`
+ `Camera::POSITION_FRONT`
    + Kind: `Integer`
+ `Camera::POSITION_BACK`
    + Kind: `Integer`

---

### Definition

```ruby
camera.save path
```

Save a frame from the camera's video stream.

### Return

`Integer`

It just returns zero for now.

---

### Definition

```ruby
camera.update
```

Advance the state of the `Camera` object. As a general rule, this is sent once per-frame.

### Return

`nil`
