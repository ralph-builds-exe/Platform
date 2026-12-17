# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Input Event Administration
#
# This Input module handles Keyboard and Gamepad events. It will automatically reopen any gamepad if it was unplugged.

module ::Input
  @prev = {}

  @held            = {}
  @repeat_delay    = 24 # frames before repeat starts
  @repeat_interval = 1  # frames between repeats

  def self.update
    update_prev

    while Event.fetching?
      update_quit
      update_gamepad
      update_keyboard
      update_mouse
    end
  end

  def self.quit?
    @quit
  end

  def self.state(input)
    instance_variable_get("@#{input}")
  end

  def self.press?(button)
    state(button)
  end

  def self.trigger?(button)
    ivar     = :"@#{button}"
    current  = instance_variable_get(ivar)
    previous = @prev[ivar]

    current && !previous
  end

  def self.repeat?(button)
    ivar    = :"@#{button}"
    current = instance_variable_get(ivar)

    return false unless current

    held = @held[ivar] || 0

    # First press (same as trigger)
    return true if held == 1

    # After delay, repeat at interval
    return (held - @repeat_delay) % @repeat_interval == 0 if held > @repeat_delay

    false
  end

  private

  def self.update_prev
    instance_variables.each do |ivar|
      prefix_button = ivar.to_s.start_with?('@gamepad_button_') || ivar.to_s.start_with?('@mouse_button_')
      prefix_key    = ivar.to_s.start_with?('@key_')
      next unless prefix_button || prefix_key

      current  = instance_variable_get(ivar)
      previous = @prev[ivar]

      # store previous state
      @prev[ivar] = current

      # update held duration
      if current
        @held[ivar] ||= 0
        @held[ivar] += 1
      else
        @held[ivar] = 0
      end
    end
  end

  def self.update_quit
    case Event.type
    when Event::QUIT
      @quit = true
    when Event::KEY_DOWN
      @quit = Event::Keyboard.key.eql?(Event::Keyboard::KEY_ESC)
    end
  end

  def self.update_gamepad
    case Event.type
    when Event::GAMEPAD_BUTTON_DOWN, Event::GAMEPAD_BUTTON_UP
      @gamepad_button_timestamp = Event::GamepadButton.timestamp
      @gamepad_button_any       = Event::GamepadButton.down?

      case Event::GamepadButton.button
      when Event::GamepadButton::S
        @gamepad_button_s           = Event::GamepadButton.down?
      when Event::GamepadButton::E
        @gamepad_button_e           = Event::GamepadButton.down?
      when Event::GamepadButton::W
        @gamepad_button_w           = Event::GamepadButton.down?
      when Event::GamepadButton::N
        @gamepad_button_n           = Event::GamepadButton.down?
      when Event::GamepadButton::BACK
        @gamepad_button_back        = Event::GamepadButton.down?
      when Event::GamepadButton::GUIDE
        @gamepad_button_guide       = Event::GamepadButton.down?
      when Event::GamepadButton::START
        @gamepad_button_start       = Event::GamepadButton.down?
      when Event::GamepadButton::L1
        @gamepad_button_l1          = Event::GamepadButton.down?
      when Event::GamepadButton::R1
        @gamepad_button_r1          = Event::GamepadButton.down?
      when Event::GamepadButton::UP
        @gamepad_button_up          = Event::GamepadButton.down?
      when Event::GamepadButton::DOWN
        @gamepad_button_down        = Event::GamepadButton.down?
      when Event::GamepadButton::LEFT
        @gamepad_button_left        = Event::GamepadButton.down?
      when Event::GamepadButton::RIGHT
        @gamepad_button_right       = Event::GamepadButton.down?
      when Event::GamepadButton::LEFT_STICK
        @gamepad_button_left_stick  = Event::GamepadButton.down?
      when Event::GamepadButton::RIGHT_STICK
        @gamepad_button_right_stick = Event::GamepadButton.down?
      end
    when Event::GAMEPAD_AXIS_MOTION
      @gamepad_axis_value     = Event::GamepadAxis.value
      @gamepad_axis_value     = 0 if Math.abs(@gamepad_axis_value) < Event::GamepadAxis::DEFAULT_DEADZONE
      @gamepad_axis_direction = Event::GamepadAxis.axis
    when Event::GAMEPAD_REMOVED
      @gamepad_device_timestamp = Event::GamepadDevice.timestamp
      @gamepad_device_which     = Event::GamepadDevice.which

      @gamepad_gamepads.each { |gamepad| gamepad.close unless gamepad.connected? }
    when Event::GAMEPAD_ADDED
      @gamepad_device_timestamp = Event::GamepadDevice.timestamp
      @gamepad_device_which     = Event::GamepadDevice.which
      @gamepad_gamepads       ||= [] 

      @gamepad_gamepads.push(Gamepad.open(@gamepad_device_which))
    end
  end

  def self.update_mouse
    case Event.type
    when Event::MOUSE_BUTTON_DOWN, Event::MOUSE_BUTTON_UP
      @mouse_button_timestamp = Event::MouseButton.timestamp
      @mouse_button_which     = Event::MouseButton.which

      case Event::MouseButton.button
      when Event::MouseButton::LEFT
        @mouse_button_left   = Event::MouseButton.down?
      when Event::MouseButton::MIDDLE
        @mouse_button_middle = Event::MouseButton.down?
      when Event::MouseButton::RIGHT
        @mouse_button_right  = Event::MouseButton.down?
      when Event::MouseButton::X1
        @mouse_button_x1     = Event::MouseButton.down?
      when Event::MouseButton::X2
        @mouse_button_x2     = Event::MouseButton.down?
      end
    when Event::MOUSE_MOTION
      @mouse_motion_timestamp  = Event::MouseMotion.timestamp
      @mouse_motion_which      = Event::MouseMotion.which
      @mouse_motion_button     = Event::MouseMotion.button
      @mouse_motion_x          = Event::MouseMotion.x
      @mouse_motion_y          = Event::MouseMotion.y
      @mouse_motion_x_relative = Event::MouseMotion.x_relative
      @mouse_motion_y_relative = Event::MouseMotion.y_relative
    when Event::MOUSE_WHEEL
      @mouse_wheel_timestamp  = Event::MouseWheel.timestamp
      @mouse_wheel_which      = Event::MouseWheel.which
      @mouse_wheel_direction  = Event::MouseWheel.direction
      @mouse_wheel_x          = Event::MouseWheel.x
      @mouse_wheel_y          = Event::MouseWheel.y
      @mouse_wheel_x_relative = Event::MouseWheel.x_relative
      @mouse_wheel_y_relative = Event::MouseWheel.y_relative
    when Event::MOUSE_ADDED
      @mouse_device_timestamp = Event::MouseDevice.timestamp
      @mouse_device_which     = Event::MouseDevice.which
    when Event::MOUSE_REMOVED
      @mouse_device_timestamp = Event::MouseDevice.timestamp
      @mouse_device_which     = Event::MouseDevice.which
    end
  end

  def self.update_keyboard
    case Event.type
    when Event::KEY_DOWN, Event::KEY_UP
      @key_timestamp = Event::Keyboard.timestamp
      @key_repeat    = Event::Keyboard.repeat?
      @key_any       = Event::Keyboard.down?

      case Event::Keyboard.key
      when Event::Keyboard::KEY_Z
        @key_z         = Event::Keyboard.down?
      when Event::Keyboard::KEY_X
        @key_x         = Event::Keyboard.down?
      when Event::Keyboard::KEY_I
        @key_i         = Event::Keyboard.down?
      when Event::Keyboard::KEY_K
        @key_k         = Event::Keyboard.down?
      when Event::Keyboard::KEY_J
        @key_j         = Event::Keyboard.down?
      when Event::Keyboard::KEY_L
        @key_l         = Event::Keyboard.down?
      when Event::Keyboard::KEY_E
        @key_e         = Event::Keyboard.down?
      when Event::Keyboard::KEY_F
        @key_f         = Event::Keyboard.down?
      when Event::Keyboard::KEY_Q
        @key_q         = Event::Keyboard.down?
      when Event::Keyboard::KEY_C
        @key_c         = Event::Keyboard.down?
      when Event::Keyboard::KEY_W, Event::Keyboard::KEY_UP
        @key_w         = Event::Keyboard.down?
      when Event::Keyboard::KEY_S, Event::Keyboard::KEY_DOWN
        @key_s         = Event::Keyboard.down?
      when Event::Keyboard::KEY_A, Event::Keyboard::KEY_LEFT
        @key_a         = Event::Keyboard.down?
      when Event::Keyboard::KEY_D, Event::Keyboard::KEY_RIGHT
        @key_d         = Event::Keyboard.down?
      when Event::Keyboard::KEY_BACKSPACE
        @key_backspace = Event::Keyboard.down?
      end
    end
  end
end
