# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the Window subsystem.

# Constants

PATH_GRAPHICS_SCRIPT = 'Graphics/Graphics.rb:'.freeze
PATH_GRAPHICS_SAVE   = 'Renderer_Savefile.bmp'.freeze

# Constants Tests

def constants_window_defined?
  %w(DEFAULT_WIDTH DEFAULT_HEIGHT).constants_defined? :within => Window
end

def constants_renderer_defined?
  %w(
      FLIP_NONE
      FLIP_HORZ
      FLIP_VERT
      BLEND_NONE
      BLEND_ALPHA
      BLEND_ADD
      BLEND_MULTIPLY
      MODE_DISABLED
      MODE_STRETCH
      MODE_LETTERBOX
      MODE_OVERSCAN
      MODE_INTEGER_SCALE
    ).constants_defined? :within => Renderer
end

def constants_window_kinds?
  Window::DEFAULT_WIDTH.int? && Window::DEFAULT_HEIGHT.int?
end

def constants_renderer_kinds?
  Renderer::FLIP_NONE.int?          &&
  Renderer::FLIP_HORZ.int?          &&
  Renderer::FLIP_VERT.int?          &&
  Renderer::BLEND_NONE.int?         &&
  Renderer::BLEND_ALPHA.int?        &&
  Renderer::BLEND_ADD.int?          &&
  Renderer::BLEND_MULTIPLY.int?     &&
  Renderer::MODE_DISABLED.int?      &&
  Renderer::MODE_STRETCH.int?       &&
  Renderer::MODE_LETTERBOX.int?     &&
  Renderer::MODE_OVERSCAN.int?      &&
  Renderer::MODE_INTEGER_SCALE.int?
end

send_test :found_at => PATH_GRAPHICS_SCRIPT, :within_block => :constants? do
  failure? constants_window_defined?
  failure? constants_renderer_defined?

  format = 'A constant under %s is returning the wrong kind!'

  failure? constants_window_kinds?,   :message => formatted_message(format, Window)
  failure? constants_renderer_kinds?, :message => formatted_message(format, Renderer)

  PASSING
end

# Instance Methods Tests

def instance_methods_window_defined?
  %w(
      show
      hide
      set_size
      width
      height
      set_title
      set_icon
      set_fullscreen
      hidden?
      fullscreen?
    ).methods_defined? :within => Window
end

def instance_methods_renderer_defined?
  %w(
      refresh
      draw
      fill_rect
      fill_point
      fill_line
      set_blend
      set_color
      set_vsync
      vsync?
      name
      max_size
      set_viewport
      save
      set_pixel
      take_screenshot
      names
      set_mode
      dest
    ).methods_defined? :within => Renderer
end

def instance_methods_point_defined?
  point = Point.new

  %w(x y).methods_defined? :within => point
end

def instance_methods_rect_defined?
  rect = Rect.new

  %w(x y w h width height).methods_defined? :within => rect
end

def instance_methods_color_defined?
  color = Color.new

  %w(r g b a red green blue alpha).methods_defined? :within => color
end

def instance_methods_image_defined?
  image = Image.new(IMAGE_BMP)

  %w(
      update
      dest
      color
      center
      angle
      flip
      blend
      angle=
      flip=
      blend=
    ).methods_defined? :within => image
end

def instance_methods_sprite_defined?
  image  = Image.new(IMAGE_BMP)
  sprite = Sprite.new(1, 1, image)

  %w(
      update
      src
      dest
      color
      center
      angle
      flip
      blend
      angle=
      flip=
      blend=
    ).methods_defined? :within => sprite
end

def instance_methods_camera_defined?
  status = PASSING
  which  = Camera.ids.first

  unless which.nil?
    camera = Camera.open(which)

    begin
      # Only testing the rendering methods here, everything else is tested in Camera.rb.
      status = %w(save update).methods_defined? :within => camera
    ensure
      camera.close
    end
  end

  status
end

def instance_methods_point_kinds?
  point = Point.new

  point.point?   &&
  point.x.float? &&
  point.y.float?
end

def instance_methods_rect_kinds?
  rect = Rect.new

  rect.rect?         &&
  rect.x.float?      &&
  rect.y.float?      &&
  rect.w.float?      &&
  rect.h.float?      &&
  rect.width.float?  &&
  rect.height.float?
end

def instance_methods_color_kinds?
  color = Color.new

  color.color?     &&
  color.r.int?     &&
  color.g.int?     &&
  color.b.int?     &&
  color.a.int?     &&
  color.red.int?   &&
  color.green.int? &&
  color.blue.int?  &&
  color.alpha.int?
end

def instance_methods_image_kinds?
  image = Image.new(IMAGE_BMP)

  image.update.nil?   &&
  image.dest.rect?    &&
  image.color.color?  &&
  image.center.point? &&
  image.angle.float?  &&
  image.flip.int?     &&
  image.blend.int?
end

def instance_methods_sprite_kinds?
  image  = Image.new(IMAGE_BMP)
  sprite = Sprite.new(1, 1, image)

  sprite.update.nil?   &&
  sprite.src.rect?     &&
  sprite.dest.rect?    &&
  sprite.color.color?  &&
  sprite.center.point? &&
  sprite.angle.float?  &&
  sprite.flip.int?     &&
  sprite.blend.int?
end

def instance_methods_camera_kinds?
  status = PASSING
  which  = Camera.ids.first

  unless which.nil?
    camera = Camera.open(which)

    begin
      # Only testing the rendering methods here, everything else is tested in Camera.rb.
      status = camera.update.nil? && camera.save(PATH_SAVE).int?
    ensure
      camera.close
    end
  end

  status
end

def instance_methods_camera_kinds?(camera, path)
  camera.save(path).int? && camera.update.nil?
end

send_test :found_at => PATH_GRAPHICS_SCRIPT, :within_block => :instance_methods? do
  failure? instance_methods_window_defined?
  failure? instance_methods_renderer_defined?
  failure? instance_methods_point_defined?
  failure? instance_methods_rect_defined?
  failure? instance_methods_color_defined?
  failure? instance_methods_image_defined?
  failure? instance_methods_sprite_defined?
  failure? instance_methods_camera_defined?

  format = 'An Instance Methods for %s is returning the wrong kind!'

  failure? instance_methods_point_kinds?,  :message => formatted_message(format, Point)
  failure? instance_methods_rect_kinds?,   :message => formatted_message(format, Rect)
  failure? instance_methods_color_kinds?,  :message => formatted_message(format, Color)
  failure? instance_methods_image_kinds?,  :message => formatted_message(format, Image)
  failure? instance_methods_sprite_kinds?, :message => formatted_message(format, Sprite)

  Camera.ids.each do |which|
    camera = Camera.open(which)

    begin
      failure? instance_methods_camera_kinds?(camera, PATH_GRAPHICS_SAVE), :message => formatted_message(format, Camera)
    ensure
      camera.close
    end
  end

  PASSING
end

# Graphics Tests

def graphics_window_visibility?
  status = Window.hidden?

  if status.eql?(true)
    Window.show

    status = Window.hidden?

    status = true if status.eql?(false)
  end

  status
end

# Check the default window dimensions and whether the change after resetting the window size.
def graphics_window_dimensions?
  status = Window.width.eql?(Window::DEFAULT_WIDTH) && Window.height.eql?(Window::DEFAULT_HEIGHT)

  if status.eql? true
    width  = 640
    height = 480

    Window.set_size(width, height)

    status = Window.width.eql?(width) && Window.height.eql?(height)
  end

  status
end

# Checks the whether the window is fullscreen or not.
def graphics_window_fullscreen?
  Window.set_fullscreen(true)  unless status_first = Window.fullscreen?
  Window.set_fullscreen(false) if     status_last  = Window.fullscreen?

  status_first.eql?(false) && status_last.eql?(true)
end

def graphics_window_size?
  graphics_window_dimensions? && graphics_window_fullscreen?
end

def graphics_window_decor?
  status = Window.set_title('Graphics Test').nil?

  if status.eql?(true)
    case ENV['XDG_SESSION_TYPE']
    when 'wayland'
      recover? { Window.set_icon(PATH_IMAGE) }
    when 'x11'
      Window.icon(PATH_IMAGE)
    else
      Log.warn(
                formatted_message(
                                  'Window System Unknown: Window.icon: found_at => %s within => %s',
                                  PATH_GRAPHICS,
                                  'window_decor?'
                                 )
              )
    end
  end

  status
end

def graphics_renderer_info?
  status_name     = Renderer.names.include?(Renderer.name)
  status_max_size = Renderer.max_size.greater_than?(0)

  status_name && status_max_size
end

def graphics_renderer_vsync?
  Renderer.set_vsync(false) if status_first = Renderer.vsync?
  Renderer.set_vsync(true)  if status_last  = Renderer.vsync?

  status_first.eql?(true) && status_last.eql?(false)
end

def graphics_renderer_blend?
  color          = Color.new(0, 0, 0, 0)
  color_graphics = Renderer.set_color(color)

  status_blend = Renderer.set_blend(Renderer::BLEND_ALPHA).eql?(Renderer::BLEND_ALPHA)
  status_color = color_graphics.red.eql?(color.red)     &&
                 color_graphics.green.eql?(color.green) &&
                 color_graphics.blue.eql?(color.blue)   &&
                 color_graphics.alpha.eql?(color.alpha)

  status_blend && status_color
end

def graphics_renderer_viewport?
  Renderer.set_viewport(Rect.new(0, 0, Window::DEFAULT_WIDTH, Window::DEFAULT_HEIGHT)).nil?
end

def graphics_renderer_screenshot?
  dest   = Rect.new(0, 0, 255, 255)
  status = false

  simulate_main_loop do
    image = Renderer.take_screenshot(dest)

    break unless image.image?

    status = image.dest.x.eql?(dest.x)          &&
             image.dest.y.eql?(dest.y)          &&
             image.dest.width.eql?(dest.width)  &&
             image.dest.height.eql?(dest.height)

    break
  end

  status
end

def graphics_renderer_save?(savefile)
  status = false

  simulate_main_loop do
    status = Renderer.save(savefile).nil?

    break
  end

  status
end

def graphics_renderer_fill_rect?
  dest      = Rect.new(0, 0, 255, 255)
  point     = Point.new(dest.x, dest.y)
  color     = Color.new
  color.red = 127
  count     = 0
  status    = false

  simulate_main_loop do
    Renderer.fill_rect(dest, color)

    pixel  = Renderer.set_pixel(point)
    status = pixel.red.eql?(127)

    break if count.eql?(1)

    count += 1
  end

  status
end

def graphics_renderer_fill_point?
  x         = 0
  y         = 0
  point     = Point.new(x, y)
  color     = Color.new
  color.red = 127
  count     = 0
  status    = false

  simulate_main_loop do
    Renderer.fill_point(point, color)

    pixel  = Renderer.set_pixel(point)
    status = pixel.red.eql?(127)

    break if count.eql?(1)

    count += 1
  end

  status
end

def graphics_renderer_fill_line?
  x1          = 0
  y1          = 0
  x2          = 1
  y2          = 1
  point_1     = Point.new(x1, y1)
  point_2     = Point.new(x2, y2)
  point_pixel = Point.new(x1, y2)
  color       = Color.new
  color.red   = 127
  count       = 0
  status      = false

  simulate_main_loop do
    Renderer.fill_line(point_1, point_2, color)

    pixel  = Renderer.set_pixel(point_pixel)
    status = pixel.red.eql?(127)

    break if count.eql?(1)

    count += 1
  end

  status
end

def graphics_renderer_fill?
  graphics_renderer_fill_rect?  &&
  graphics_renderer_fill_point? &&
  graphics_renderer_fill_line?
end

def graphics_renderer_mode?
  Renderer.set_mode.nil?
end

def graphics_renderer_dest?
  Renderer.dest.rect?
end

def expected_dest?(image, x: 0, y: 0, width: 0, height: 0)
  image.dest.x.eql?(x)          &&
  image.dest.y.eql?(y)          &&
  image.dest.width.eql?(width)  &&
  image.dest.height.eql?(height)
end

def expected_src?(image, x: 0, y: 0, width: 0, height: 0)
  image.src.x.eql?(x)          &&
  image.src.y.eql?(y)          &&
  image.src.width.eql?(width)  &&
  image.src.height.eql?(height)
end

def expected_color?(image, red: 0, green: 0, blue: 0, alpha: 0)
  image.color.red.eql?(red)     &&
  image.color.green.eql?(green) &&
  image.color.blue.eql?(blue)   &&
  image.color.alpha.eql?(alpha)
end

def expected_center?(image, x: 0, y: 0)
  image.center.x.eql?(x) && image.center.y.eql?(y)
end

def graphics_rendering_image?(path)
  status_update = nil
  status_dest   = nil
  status_color  = nil
  status_center = nil
  status_angle  = nil
  status_flip   = nil
  status_blend  = nil
  image         = Image.new(path)

  simulate_main_loop do
    image.dest.x += 1
    image.dest.y += 1
    image.dest.w -= 2
    image.dest.h -= 2

    status_dest = expected_dest?(
                                  image,
                                  x:      1.0,
                                  y:      1.0,
                                  width:  254.0,
                                  height: 254.0
                                )

    image.color.red   -= 1
    image.color.green -= 1
    image.color.blue  -= 1
    image.color.alpha -= 1

    status_color = expected_color?(
                                    image,
                                    red:   254,
                                    green: 254,
                                    blue:  254,
                                    alpha: 254
                                  )

    image.center.x += 2
    image.center.y += 2

    status_center = expected_center?(image, x: 2.0, y: 2.0)

    image.angle += 2.2
    status_angle = image.angle.eql?(2.2)

    image.flip  = Renderer::FLIP_VERT
    status_flip = image.flip.eql?(Renderer::FLIP_VERT)

    image.blend  = Renderer::BLEND_ALPHA
    status_blend = image.blend.eql?(Renderer::BLEND_ALPHA)

    status_update = image.update.nil?

    break
  end

  status_update &&
  status_dest   &&
  status_center &&
  status_angle  &&
  status_flip   &&
  status_blend
end

def graphics_rendering_image_clone?(path)
  status_update = nil
  status_dest   = nil
  status_color  = nil
  status_center = nil
  status_angle  = nil
  status_flip   = nil
  status_blend  = nil
  image         = Image.new(path)
  clone         = image.clone

  simulate_main_loop do
    clone.dest.x += 1
    clone.dest.y += 1
    clone.dest.w -= 2
    clone.dest.h -= 2

    status_dest = expected_dest?(
                                  clone,
                                  x:      1.0,
                                  y:      1.0,
                                  width:  254.0,
                                  height: 254.0
                                )

    clone.color.red   -= 1
    clone.color.green -= 1
    clone.color.blue  -= 1
    clone.color.alpha -= 1

    status_color = expected_color?(
                                    clone,
                                    red:   254,
                                    green: 254,
                                    blue:  254,
                                    alpha: 254
                                  )

    clone.center.x += 2
    clone.center.y += 2
    status_center  = expected_center?(clone, x: 2.0, y: 2.0)

    clone.angle += 2.2
    status_angle = clone.angle.eql?(2.2)

    clone.flip  = Renderer::FLIP_VERT
    status_flip = clone.flip.eql?(Renderer::FLIP_VERT)

    clone.blend  = Renderer::BLEND_ALPHA
    status_blend = clone.blend.eql?(Renderer::BLEND_ALPHA)

    status_update = clone.update.nil?

    break
  end

  status_update &&
  status_dest   &&
  status_center &&
  status_angle  &&
  status_flip   &&
  status_blend
end

def graphics_rendering_sprite?(path, vert, horz)
  status_update = nil
  status_dest   = nil
  status_src    = nil
  status_color  = nil
  status_center = nil
  status_angle  = nil
  status_flip   = nil
  status_blend  = nil
  image         = Image.new(path)
  sprite        = Sprite.new(vert, horz, image)

  simulate_main_loop do
    sprite.dest.x += 1
    sprite.dest.y += 1
    sprite.dest.w -= 2
    sprite.dest.h -= 2

    status_dest = expected_dest?(
                                  sprite,
                                  x:      1.0,
                                  y:      1.0,
                                  width:  254.0,
                                  height: 254.0
                                )

    sprite.src.x += 1
    sprite.src.y += 1
    sprite.src.w -= 2
    sprite.src.h -= 2

    status_src = expected_src?(
                                sprite,
                                x:      1.0,
                                y:      1.0,
                                width:  254.0,
                                height: 254.0
                              )

    sprite.color.red   -= 1
    sprite.color.green -= 1
    sprite.color.blue  -= 1
    sprite.color.alpha -= 1

    status_color = expected_color?(
                                    sprite,
                                    red:   254,
                                    green: 254,
                                    blue:  254,
                                    alpha: 254
                                  )

    sprite.center.x += 2
    sprite.center.y += 2
    status_center = expected_center?(sprite, x: 2.0, y: 2.0)

    sprite.angle += 2.2
    status_angle = sprite.angle.eql?(2.2)

    sprite.flip = Renderer::FLIP_VERT
    status_flip = sprite.flip.eql?(Renderer::FLIP_VERT)

    sprite.blend = Renderer::BLEND_ALPHA
    status_blend = sprite.blend.eql?(Renderer::BLEND_ALPHA)

    status_update = sprite.update.nil?

    break
  end

  status_update &&
  status_dest   &&
  status_center &&
  status_angle  &&
  status_flip   &&
  status_blend
end

def graphics_rendering_sprite_clone?(path, vert, horz)
  status_update = nil
  status_dest   = nil
  status_src    = nil
  status_color  = nil
  status_center = nil
  status_angle  = nil
  status_flip   = nil
  status_blend  = nil
  image         = Image.new(path)
  sprite        = Sprite.new(vert, horz, image)
  clone         = sprite.clone

  simulate_main_loop do
    clone.dest.x += 1
    clone.dest.y += 1
    clone.dest.w -= 2
    clone.dest.h -= 2

    status_dest = expected_dest?(
                                 clone,
                                 x:      1.0,
                                 y:      1.0,
                                 width:  254.0,
                                 height: 254.0
                                )

    clone.src.x += 1
    clone.src.y += 1
    clone.src.w -= 2
    clone.src.h -= 2

    status_src = expected_src?(
                                 clone,
                                 x:      1.0,
                                 y:      1.0,
                                 width:  254.0,
                                 height: 254.0
                                )

    clone.color.red   -= 1
    clone.color.green -= 1
    clone.color.blue  -= 1
    clone.color.alpha -= 1

    status_color = expected_color?(
                                   clone,
                                   red:   254,
                                   green: 254,
                                   blue:  254,
                                   alpha: 254
                                  )

    clone.center.x += 2
    clone.center.y += 2
    status_center = expected_center?(clone, x: 2.0, y: 2.0)

    clone.angle += 2.2
    status_angle = clone.angle.eql?(2.2)

    clone.flip  = Renderer::FLIP_VERT
    status_flip = clone.flip.eql?(Renderer::FLIP_VERT)

    clone.blend  = Renderer::BLEND_ALPHA
    status_blend = clone.blend.eql?(Renderer::BLEND_ALPHA)

    status_update = clone.update.nil?

    break
  end

  status_update &&
  status_dest   &&
  status_center &&
  status_angle  &&
  status_flip   &&
  status_blend
end

def graphics_rendering_camera?
  status = PASSING
  which  = Camera.ids.first

  unless which.nil?
    camera = Camera.open(which)

    begin
      count  = 0

      simulate_main_loop do
        status = camera.update.nil?

        break if count.eql?(1)

        count += 1
      end
    ensure
      camera.close
    end
  end

  status
end

def graphics_camera_update?(camera)
  status = false
  count  = 0
  limit  = 64

  simulate_main_loop do
    status = camera.update.nil?
    break if count.eql?(limit)
    count += 1
  end

  status
end

def graphics_camera_save?(camera, path)
  status = false
  count  = 0
  limit  = 1

  simulate_main_loop do
    status = camera.save(path).eql?(0)
    break if count.eql?(limit)
    count += 1
  end

  status
end

send_test :found_at => PATH_GRAPHICS_SCRIPT, :within_block => :graphics? do
  # Window Tests

  failure? graphics_window_visibility?, :message => 'The Window visibility test failed!'
  failure? graphics_window_size?,       :message => 'The Window size test failed!'
  failure? graphics_window_decor?,      :message => 'The Window decorations test failed!'

  # Renderer Tests

  failure? graphics_renderer_info?,       :message => 'The Renderer info test failed!'
  failure? graphics_renderer_vsync?,      :message => 'The Renderer vsync test failed!'
  failure? graphics_renderer_blend?,      :message => 'The Renderer blend test failed!'
  failure? graphics_renderer_viewport?,   :message => 'The Renderer viewport test failed!'
  failure? graphics_renderer_screenshot?, :message => 'The Renderer screenshot test failed!'
  failure? graphics_renderer_save?(PATH_GRAPHICS_SAVE), :message => 'The Renderer save test failed!'
  failure? graphics_renderer_fill?,       :message => 'The Renderer fill test failed!'
  failure? graphics_renderer_mode?,       :message => 'The Renderer mode test failed!'
  failure? graphics_renderer_dest?,       :message => 'The Renderer mode test failed!'

  # Rendering Tests

  horz = 1
  vert = 1

  failure? graphics_rendering_image?(IMAGE_BMP),                    :message => 'The Image rendering test failed!'
  failure? graphics_rendering_image_clone?(IMAGE_BMP),              :message => 'The Image rendering clone test failed!'
  failure? graphics_rendering_sprite?(IMAGE_BMP, horz, vert),       :message => 'The Sprite rendering test failed!'
  failure? graphics_rendering_sprite_clone?(IMAGE_BMP, horz, vert), :message => 'The Sprite rendering clone test failed!'

  Camera.ids.each do |which|
    camera = Camera.open(which)

    begin
      failure? graphics_camera_update?(camera),                    :message => 'Camera update test failed!'
      failure? graphics_camera_save?(camera, PATH_GRAPHICS_SAVE),  :message => 'Camera save test failed!'
    ensure
      camera.close
    end
  end

  PASSING
end
