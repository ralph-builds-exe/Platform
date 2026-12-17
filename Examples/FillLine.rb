# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Renderer.fill_line is used to create a gradient color rectangle.
# It's ranges from red to blue, horizontally.

def gradient_fill_rect(x, y, w, h, color_start, color_end, color_result)
  point_1 ||= Point.new
  point_2 ||= Point.new

  0.upto(w) do |i|
    t = i.to_f / (w - 1)

    color_result.red   = color_start.red   + t * (color_end.red   - color_start.red)
    color_result.green = color_start.green + t * (color_end.green - color_start.green)
    color_result.blue  = color_start.blue  + t * (color_end.blue  - color_start.blue)
    color_result.alpha = color_start.alpha + t * (color_end.alpha - color_start.alpha)

    point_1.x = x + i
    point_1.y = y

    point_2.x = x + i
    point_2.y = y + h - 1

    Renderer.fill_line point_1, point_2, color_result
  end
end

Window.show

color_start  = Color.new 255, 0, 0
color_end    = Color.new 0, 0, 255
color_result = Color.new

while true
  Input.update
  break if Input.quit?
  Renderer.refresh

  gradient_fill_rect(100, 100, 300, 100, color_start, color_end, color_result)

  Renderer.draw
end
