# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the expected condtions of various environments.

path = 'Environments/NoGraphics.rb'

send_test :found_at => path, :within_block => :env_no_graphics? do
  !ENV['PLATFORM_NO_GRAPHICS'].nil?
end

send_test :found_at => path, :within_block => :no_graphics? do
  recover? { Window.show }
end
