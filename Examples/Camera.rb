# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Stream video from your camera, and save a frame when the 'z' key is pressed.

Window.show

which       = Camera.ids.first

if which.nil?
  Log.error 'No camera was found!'
  return nil
end

camera      = Camera.open(which)
output_path = 'SavefileCamera.bmp'

while true
  Input.update
  break if Input.quit?
  Renderer.refresh

  # Save the current frame to an image file.

  if Input.trigger?(:key_z)
    camera.save(output_path)

    Log.info('Saved!!')
  end

  # Render frames from the camera.

  camera.update
  Renderer.draw
end

camera.close
