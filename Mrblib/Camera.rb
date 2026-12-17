# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Represents Camera Devices

class ::Camera
  def self.open(which, dest=Rect.new(0, 0, Window::DEFAULT_WIDTH, Window::DEFAULT_HEIGHT))
    camera = self.new(which, dest)

    if block_given?

      begin
        obj = yield(camera)
      ensure
        camera.close
      end

      return obj
    end

    camera
  end
end
