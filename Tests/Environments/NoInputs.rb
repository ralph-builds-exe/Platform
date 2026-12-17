# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the expected condtions of various environments.

path = 'Environments/NoInputs.rb'

send_test :found_at => path, :within_block => :env_no_inputs? do
  !ENV['PLATFORM_NO_INPUTS'].nil?
end

send_test :found_at => path, :within_block => :no_inputs? do
  recover? { Event.fetching? }
end
