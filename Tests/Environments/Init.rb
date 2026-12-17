# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Entry Point

if ENV['PLATFORM_PHYSFS_ARCHIVE'].eql? 'Test.zip'
  load_mrb 'Test.rb'
  load_mrb 'PhysfsFile.rb'
  load_mrb 'PhysfsFileUtils.rb'
  load_mrb 'PhysfsFileUtilsStat.rb'
else
  load_mrb '../../Test.rb'
  load_mrb 'SDLFile.rb'
  load_mrb 'SDLFileUtils.rb'
  load_mrb 'SDLFileUtilsStat.rb'
end

load_mrb 'NoGraphics.rb'
load_mrb 'NoInputs.rb'
load_mrb 'NoAudio.rb'

load_native 'Test.so'

found_at = 'Environments/Init.rb'

# The native_test? method should be defined in Test.so.
value_a = native_test?
value_b = false
assert_true "#{found_at}: native_test?", value_a, value_b
