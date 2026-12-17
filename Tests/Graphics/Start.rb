# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Entry Point
#
# Most of the objects in Graphics Subsystem revolve around the renderer. So, those are tested in the Graphics.rb file.
# However there are some objects(or aspects of them) that don't, and they are tested seperately in there own scripts.

load_mrb '../../Test.rb'

# Assets Paths

IMAGE_BMP = 'Rect.bmp'.freeze
IMAGE_PNG = 'Rect.png'.freeze

# Test Scripts

load_mrb 'Object.rb'
load_mrb 'Camera.rb'
load_mrb 'Cursor.rb'
load_mrb 'Graphics.rb'
