# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the Event subsystem.

# Constants

PATH_GAMEPAD_SCRIPT = 'Events/Gamepad.rb'
# Name + buttons. This part never changes.
PARTIAL_MAPPING = 'Generic Gamepad,a:b0,b:b1,x:b2,y:b3,start:b7,back:b6,leftx:a0,lefty:a1'.freeze
GUID            = '03000000abcd00001234000000000000'.freeze
MAPPING         =  GUID + ',' + PARTIAL_MAPPING

# Constants Tests

def constants_defined?
  %w(
      RUMBLE_MAX
      RUMBLE_MIN
      POWERSTATE_UNKNOWN
      POWERSTATE_ON_BATTERY
      POWERSTATE_NO_BATTERY
      POWERSTATE_CHARGING
      POWERSTATE_CHARGED
      CONNECTION_UNKNOWN
      CONNECTION_WIRED
      CONNECTION_WIRELESS
    ).constants_defined? :within => Gamepad
end

def constants_kinds?
  Gamepad::RUMBLE_MAX.int?            &&
  Gamepad::RUMBLE_MIN.int?            &&
  Gamepad::POWERSTATE_UNKNOWN.int?    &&
  Gamepad::POWERSTATE_ON_BATTERY.int? &&
  Gamepad::POWERSTATE_NO_BATTERY.int? &&
  Gamepad::POWERSTATE_CHARGING.int?   &&
  Gamepad::POWERSTATE_CHARGED.int?    &&
  Gamepad::CONNECTION_UNKNOWN.int?    &&
  Gamepad::CONNECTION_WIRED.int?      &&
  Gamepad::CONNECTION_WIRELESS.int?
end

def constants_values?
  Gamepad::RUMBLE_MAX.eql?(65535) && Gamepad::RUMBLE_MIN.eql?(0)
end

send_test :found_at => PATH_GAMEPAD_SCRIPT, :within_block => :constants? do
  failure? constants_defined?

  format = 'A Gamepad Constant is the wrong %s!'

  failure? constants_kinds?,  :message => formatted_message(format, 'kind')
  failure? constants_values?, :message => formatted_message(format, 'value')

  PASSING
end

# Class Methods Tests

def class_methods_defined?
  %w(ids name add_mapping reload_mappings open).methods_defined? :within => Gamepad
end

def class_methods_ids?
  status = PASSING
  ids    = Gamepad.ids

  if ids.array?
    ids.each { |i| break unless status = i.int? }
  else
    status = FAILURE
  end

  status
end

def class_methods_name?
  status = PASSING

  Gamepad.ids.each do |i|
    name   = Gamepad.name(i)
    status = name.string? && !name.empty?
  end

  status
end

def class_methods_add_mapping?
  status_added   = Gamepad.add_mapping(MAPPING).eql?(:added)
  status_updated = Gamepad.add_mapping(MAPPING).eql?(:updated)

  status_added && status_updated
end

def class_methods_reload_mappings?
  Gamepad.reload_mappings

  # This assumes that Gamepad.add_mapping was called before hand, if so
  # the return status should be :added, and not :updated after reloading.
  status = Gamepad.add_mapping(MAPPING).eql?(:added)

  # Just resetting. This should work if all goes well.
  Gamepad.reload_mappings

  status
end

def class_methods_open?
  status = PASSING

  Gamepad.ids.each do |which|
    gamepad = Gamepad.open(which)

    begin
      status_kind = gamepad.is_a?(Gamepad)
    ensure
      gamepad.close
    end

    status = status_kind && gamepad.closed?

    break unless status
  end

  status
end

send_test :found_at => PATH_GAMEPAD_SCRIPT, :within_block => :class_methods? do
  failure? class_methods_defined?

  failure? class_methods_ids?,             :message => 'Gamepad IDs testing failed!'
  failure? class_methods_name?,            :message => 'A Gamepad name is invalid!'
  failure? class_methods_add_mapping?,     :message => 'The mapping failed to be added or updated!'
  failure? class_methods_reload_mappings?, :message => 'The mapping failed to be reloaded!'
  failure? class_methods_open?,            :message => 'Gamepad failed to be opened!'

  PASSING
end

# Instance Methods Tests

def instance_methods_defined?(gamepad)
  %w(
      name
      rumble?
      rumble
      rumble_triggers?
      rumble_triggers
      led?
      led
      power_state
      percentage
      connected?
      connection_state
      mapping
      mapping=
      guid
    ).methods_defined? :within => gamepad
end

def rumble_kind?(gamepad)
  status = gamepad.rumble?

  return FAILURE unless status.bool?

  if status
    gamepad.rumble(0, 0, 0).nil?
  else
    SKIPPING
  end
end

def rumble_triggers_kind?(gamepad)
  status = gamepad.rumble_triggers?

  return FAILURE unless status.bool?

  if status
    gamepad.rumble_triggers(0, 0, 0).nil?
  else
    SKIPPING
  end
end

def led?(gamepad)
  status = gamepad.led?

  return FAILURE unless status.bool?

  if status
    gamepad.led(0, 0, 0).nil?
  else
    SKIPPING
  end
end

def instance_methods_kinds?(gamepad)
  gamepad.name.string?            &&
  rumble_kind?(gamepad)           &&
  rumble_triggers_kind?(gamepad)  &&
  led?(gamepad)                   &&
  gamepad.power_state.int?        &&
  gamepad.percentage.int?         &&
  gamepad.connected?.bool?        &&
  gamepad.connection_state.int?   &&
  gamepad.mapping.string?         &&
  gamepad.guid.string?
end

def instance_methods_clone?(gamepad)
  recover? { gamepad.clone }
end

def instance_methods_name?(gamepad, which)
  gamepad.name.eql?(Gamepad.name(which))
end

def instance_methods_rumble?(gamepad)
  begin
    gamepad.rumble(Gamepad::RUMBLE_MIN, Gamepad::RUMBLE_MIN, 8) if gamepad.rumble?
  rescue
    return FAILURE
  end

  PASSING
end

def instance_methods_rumble_triggers?(gamepad)
  begin
    gamepad.rumble_triggers(Gamepad::RUMBLE_MIN, Gamepad::RUMBLE_MIN, 8) if gamepad.rumble_triggers?
  rescue
    return FAILURE
  end

  PASSING
end

def instance_methods_led?(gamepad)
  begin
    gamepad.led(0, 0, 0) if gamepad.led?
  rescue
    return FAILURE
  end

  PASSING
end

def instance_methods_power_state?(gamepad)
  power_state = gamepad.power_state

  power_state.eql?(Gamepad::POWERSTATE_UNKNOWN)     ||
  power_state.eql?(Gamepad::POWERSTATE_ON_BATTERY)  ||
  power_state.eql?(Gamepad::POWERSTATE_NO_BATTERY)  ||
  power_state.eql?(Gamepad::POWERSTATE_CHARGING)    ||
  power_state.eql?(Gamepad::POWERSTATE_CHARGED)
end

def instance_methods_percentage?(gamepad)
  power_state = gamepad.power_state

  if power_state.eql?(Gamepad::POWERSTATE_UNKNOWN)
    gamepad.percentage.eql?(-1)
  else
    percentage = gamepad.percentage

    percentage.greater_than?(0) && percentage.less_than?(101)
  end
end

def instance_methods_connection?(gamepad)
  if gamepad.connected?
    state = gamepad.connection_state

    state.eql?(Gamepad::CONNECTION_UNKNOWN)   ||
    state.eql?(Gamepad::CONNECTION_WIRED)     ||
    state.eql?(Gamepad::CONNECTION_WIRELESS)
  end
end

def instance_methods_mapping?(gamepad)
  status_initial_mapping = !gamepad.mapping.empty?
  gamepad.mapping        = MAPPING
  status_set_mapping     = gamepad.mapping.include?(PARTIAL_MAPPING)

  status_initial_mapping && status_set_mapping
end

def instance_methods_guid?(gamepad)
  gamepad.guid.eql?(gamepad.mapping.split(',').first)
end

send_test :found_at => PATH_GAMEPAD_SCRIPT, :within_block => :instance_methods? do
  Gamepad.ids.each do |which|
    gamepad = Gamepad.open(which)

    begin
      failure? instance_methods_defined?(gamepad)

      format_kind  = 'An Instance Method is the wrong %s!'

      failure? instance_methods_kinds?(gamepad),           :message => formatted_message(format_kind, 'kind')
      failure? instance_methods_clone?(gamepad),           :message => 'The Gamepad object is expected to fail if cloned!'
      failure? instance_methods_name?(gamepad, which),     :message => "The Gamepad's name is invalid!"
      failure? instance_methods_rumble?(gamepad),          :message => "The Gamepad's rumble test failed!"
      failure? instance_methods_rumble_triggers?(gamepad), :message => "The Gamepad's rumble triggers test failed!"
      failure? instance_methods_led?(gamepad),             :message => "The Gamepad's LED test failed!"
      failure? instance_methods_power_state?(gamepad),     :message => "The Gamepad's Power State test failed!"
      failure? instance_methods_percentage?(gamepad),      :message => "The Gamepad's percentage test failed!"
      failure? instance_methods_connection?(gamepad),      :message => "The Gamepad's connection test failed!"
      failure? instance_methods_mapping?(gamepad),         :message => "The Gamepad's mapping test failed!"
      failure? instance_methods_guid?(gamepad),            :message => "The Gamepad's GUID test failed!"
    ensure
      gamepad.close
    end
  end

  PASSING
end
