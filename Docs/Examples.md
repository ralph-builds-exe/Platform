*Document Written By: Ralph Desir*

In the `Examples` folder are a few examples of scripts demonstrating some things *The Platform* can do. Each script has
its own compiled bytecode file. After compiling the build, you can navigate to the `Examples` folder and run each script
on The Platform. You'll have to specify each script as the starter script/entry point.

#### How to run each script:

**Description:** Use the 'z' key to start recording and the 'x' key to turn off recording.
```sh
PLATFORM_START_PATH="AudioRecorder.rb" ../platform
```

**Description:** Stream video from your camera, and save a frame when the 'z' key is pressed.
```sh
PLATFORM_START_PATH="Camera.rb" ../platform
```

**Description:** Renderer.fill_line is used to create a gradient color rectangle.
```sh
PLATFORM_START_PATH="FillLine.rb" ../platform
```

**Description:** Use the first gamepad to move a rectangle around the screen in all directions with rumble effect for gamepads
that have rumble.
```sh
PLATFORM_START_PATH="Gamepad.rb" ../platform
```

**Description:** Audio playback demonstration.
```sh
PLATFORM_START_PATH="Sounds.rb" ../platform
```

**Description:** Display three sprites.
```sh
PLATFORM_START_PATH="Sprites.rb" ../platform
```

---

#### How to run each compiled script:

**Description:** Use the 'z' key to start recording and the 'x' key to turn off recording.
```sh
PLATFORM_START_PATH="AudioRecorder.mrb" ../platform
```

**Description:** Stream video from your camera, and save a frame when the 'z' key is pressed.
```sh
PLATFORM_START_PATH="Camera.mrb" ../platform
```

**Description:** Renderer.fill_line is used to create a gradient color rectangle.
```sh
PLATFORM_START_PATH="FillLine.mrb" ../platform
```

**Description:** Use the first gamepad to move a rectangle around the screen in all directions with rumble effect for gamepads
that have rumble.
```sh
PLATFORM_START_PATH="Gamepad.mrb" ../platform
```

**Description:** Audio playback demonstration.
```sh
PLATFORM_START_PATH="Sounds.mrb" ../platform
```

**Description:** Display three sprites.
```sh
PLATFORM_START_PATH="Sprites.mrb" ../platform
```
