# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Kernel Namespace Methods

# I know... I see it...
# I just want to keep loading this in with Src/KernelModule.c, that load_native can be in close visual
# proximity to load_native_basic, which is defined there.
class ::Object
  def load_native(path)
    load_native_basic(absolute_path(path))
  end
end
