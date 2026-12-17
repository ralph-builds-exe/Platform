# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the Event subsystem.

# Constants

PATH_EVENT_SCRIPT = 'Inputs/Event.rb'

# Constants Defined Tests

def constants_defined_event?
  %w(
      QUIT
      KEY_DOWN
      STATE_PRESSED
      STATE_RELEASED
      GAMEPAD_BUTTON_DOWN
      GAMEPAD_BUTTON_UP
      GAMEPAD_AXIS_MOTION
      GAMEPAD_REMOVED
      GAMEPAD_ADDED
      GAMEPAD_TOUCHPAD_DOWN
      GAMEPAD_TOUCHPAD_MOTION
      GAMEPAD_TOUCHPAD_UP
      GAMEPAD_SENSOR_UPDATE
      MOUSE_ADDED
      MOUSE_REMOVED
      MOUSE_BUTTON_DOWN
      MOUSE_BUTTON_UP
      MOUSE_MOTION
      MOUSE_WHEEL
      KEYBOARD_ADDED
      KEYBOARD_REMOVED
      AUDIO_DEVICE_ADDED
      AUDIO_DEVICE_REMOVED
      AUDIO_DEVICE_FORMAT_CHANGED
      CAMERA_DEVICE_ADDED
      CAMERA_DEVICE_REMOVED
      CAMERA_DEVICE_APPROVED
      CAMERA_DEVICE_DENIED
      SENSOR_UPDATE
    ).constants_defined? :within => Event
end

def constants_defined_keyboard?
  %w(
      KEY_Z
      KEY_X
      KEY_I
      KEY_J
      KEY_K
      KEY_L
      KEY_W
      KEY_S
      KEY_A
      KEY_D
      KEY_UP
      KEY_DOWN
      KEY_LEFT
      KEY_RIGHT
      KEY_C
      KEY_V
      KEY_SPACE
      KEY_ENTER
      KEY_E
      KEY_F
      KEY_Q
      KEY_R
      KEY_LCTRL
      KEY_RCTRL
      KEY_LSHIFT
      KEY_RSHIFT
      KEY_LALT
      KEY_RALT
      KEY_PAD_7
      KEY_PAD_8
      KEY_PAD_9
      KEY_PAD_4
      KEY_PAD_6
      KEY_PAD_1
      KEY_PAD_2
      KEY_PAD_3
      KEY_ESC
      KEY_BACKSPACE
    ).constants_defined? :within => Event::Keyboard
end

def constants_defined_gamepad_button?
  %w(
      S
      E
      W
      N
      BACK
      GUIDE
      START
      LEFT_STICK
      RIGHT_STICK
      L1
      R1
      UP
      DOWN
      LEFT
      RIGHT
    ).constants_defined? :within => Event::GamepadButton
end

def constants_defined_gamepad_axis?
  %w(
      DEFAULT_DEADZONE
      LEFTX
      LEFTY
      RIGHTX
      RIGHTY
      TRIGGER_LEFT
      TRIGGER_RIGHT
    ).constants_defined? :within => Event::GamepadAxis
end

def constants_defined_mouse_button?
  %w(LEFT MIDDLE RIGHT X1 X2).constants_defined? :within => Event::MouseButton
end

def constants_defined_mouse_wheel?
  %w(DIRECTION_NORMAL DIRECTION_FLIPPED).constants_defined? :within => Event::MouseWheel
end

send_test :found_at => PATH_EVENT_SCRIPT, :within_block => :constants_defined? do
  failure? constants_defined_event?
  failure? constants_defined_keyboard?
  failure? constants_defined_gamepad_button?
  failure? constants_defined_gamepad_axis?
  failure? constants_defined_mouse_button?
  failure? constants_defined_mouse_wheel?

  PASSING
end

# Methods Defined Tests

def methods_defined_event?
  %w(fetching? type).methods_defined? :within => Event
end

def methods_defined_keyboard?
  %w(timestamp down? repeat? key).methods_defined? :within => Event::Keyboard
end

def methods_defined_keyboard_device?
  %w(timestamp which).methods_defined? :within => Event::KeyboardDevice
end

def methods_defined_gamepad_device?
  %w(timestamp which).methods_defined? :within => Event::GamepadDevice
end

def methods_defined_gamepad_button?
  %w(timestamp which button down?).methods_defined? :within => Event::GamepadButton
end

def methods_defined_gamepad_axis?
  %w(timestamp which axis value).methods_defined? :within => Event::GamepadAxis
end

def methods_defined_gamepad_touchpad?
  %w(timestamp which finger x y pressure).methods_defined? :within => Event::GamepadTouchpad
end

def methods_defined_gamepad_sensor?
  %w(timestamp timestamp_sensor which sensor data).methods_defined? :within => Event::GamepadSensor
end

def methods_defined_mouse_device?
  %w(timestamp which).methods_defined? :within => Event::MouseDevice
end

def methods_defined_mouse_button?
  %w(timestamp which button down? clicks x y).methods_defined? :within => Event::MouseButton
end

def methods_defined_mouse_motion?
  %w(timestamp which button x y x_relative y_relative).methods_defined? :within => Event::MouseMotion
end

def methods_defined_mouse_wheel?
  %w(timestamp which direction x y x_relative y_relative).methods_defined? :within => Event::MouseWheel
end

def methods_defined_audio_device?
  %w(timestamp which recording?).methods_defined? :within => Event::AudioDevice
end

def methods_defined_camera_device?
  %w(timestamp which).methods_defined? :within => Event::CameraDevice
end

send_test :found_at => PATH_EVENT_SCRIPT, :within_block => :methods_defined? do
  failure? methods_defined_event?
  failure? methods_defined_keyboard?
  failure? methods_defined_keyboard_device?
  failure? methods_defined_gamepad_device?
  failure? methods_defined_gamepad_button?
  failure? methods_defined_gamepad_axis?
  failure? methods_defined_gamepad_touchpad?
  failure? methods_defined_gamepad_sensor?
  failure? methods_defined_mouse_device?
  failure? methods_defined_mouse_button?
  failure? methods_defined_mouse_motion?
  failure? methods_defined_mouse_wheel?
  failure? methods_defined_audio_device?
  failure? methods_defined_camera_device?

  PASSING
end

# Constants Kinds Tests

def constants_kinds_event?
  Event::QUIT.int?                        &&
  Event::KEY_DOWN.int?                    &&
  Event::STATE_PRESSED.bool?              &&
  Event::STATE_RELEASED.bool?             &&
  Event::GAMEPAD_BUTTON_DOWN.int?         &&
  Event::GAMEPAD_BUTTON_UP.int?           &&
  Event::GAMEPAD_AXIS_MOTION.int?         &&
  Event::GAMEPAD_REMOVED.int?             &&
  Event::GAMEPAD_ADDED.int?               &&
  Event::GAMEPAD_TOUCHPAD_DOWN.int?       &&
  Event::GAMEPAD_TOUCHPAD_MOTION.int?     &&
  Event::GAMEPAD_TOUCHPAD_UP.int?         &&
  Event::GAMEPAD_SENSOR_UPDATE.int?       &&
  Event::MOUSE_ADDED.int?                 &&
  Event::MOUSE_REMOVED.int?               &&
  Event::MOUSE_BUTTON_DOWN.int?           &&
  Event::MOUSE_BUTTON_UP.int?             &&
  Event::MOUSE_MOTION.int?                &&
  Event::MOUSE_WHEEL.int?                 &&
  Event::KEYBOARD_ADDED.int?              &&
  Event::KEYBOARD_REMOVED.int?            &&
  Event::AUDIO_DEVICE_ADDED.int?          &&
  Event::AUDIO_DEVICE_REMOVED.int?        &&
  Event::AUDIO_DEVICE_FORMAT_CHANGED.int? &&
  Event::CAMERA_DEVICE_ADDED.int?         &&
  Event::CAMERA_DEVICE_REMOVED.int?       &&
  Event::CAMERA_DEVICE_APPROVED.int?      &&
  Event::CAMERA_DEVICE_DENIED.int?        &&
  Event::SENSOR_UPDATE.int?
end

def constants_kinds_keyboard?
  Event::Keyboard::KEY_Z.int?         &&
  Event::Keyboard::KEY_X.int?         &&
  Event::Keyboard::KEY_I.int?         &&
  Event::Keyboard::KEY_J.int?         &&
  Event::Keyboard::KEY_K.int?         &&
  Event::Keyboard::KEY_L.int?         &&
  Event::Keyboard::KEY_W.int?         &&
  Event::Keyboard::KEY_S.int?         &&
  Event::Keyboard::KEY_A.int?         &&
  Event::Keyboard::KEY_D.int?         &&
  Event::Keyboard::KEY_UP.int?        &&
  Event::Keyboard::KEY_DOWN.int?      &&
  Event::Keyboard::KEY_LEFT.int?      &&
  Event::Keyboard::KEY_RIGHT.int?     &&
  Event::Keyboard::KEY_C.int?         &&
  Event::Keyboard::KEY_V.int?         &&
  Event::Keyboard::KEY_SPACE.int?     &&
  Event::Keyboard::KEY_ENTER.int?     &&
  Event::Keyboard::KEY_E.int?         &&
  Event::Keyboard::KEY_F.int?         &&
  Event::Keyboard::KEY_Q.int?         &&
  Event::Keyboard::KEY_R.int?         &&
  Event::Keyboard::KEY_LCTRL.int?     &&
  Event::Keyboard::KEY_RCTRL.int?     &&
  Event::Keyboard::KEY_LSHIFT.int?    &&
  Event::Keyboard::KEY_RSHIFT.int?    &&
  Event::Keyboard::KEY_LALT.int?      &&
  Event::Keyboard::KEY_RALT.int?      &&
  Event::Keyboard::KEY_PAD_7.int?     &&
  Event::Keyboard::KEY_PAD_8.int?     &&
  Event::Keyboard::KEY_PAD_9.int?     &&
  Event::Keyboard::KEY_PAD_4.int?     &&
  Event::Keyboard::KEY_PAD_6.int?     &&
  Event::Keyboard::KEY_PAD_1.int?     &&
  Event::Keyboard::KEY_PAD_2.int?     &&
  Event::Keyboard::KEY_PAD_3.int?     &&
  Event::Keyboard::KEY_ESC.int?       &&
  Event::Keyboard::KEY_BACKSPACE.int?
end

def constants_kinds_gamepad_button?
  Event::GamepadButton::S.int?           &&
  Event::GamepadButton::E.int?           &&
  Event::GamepadButton::W.int?           &&
  Event::GamepadButton::N.int?           &&
  Event::GamepadButton::BACK.int?        &&
  Event::GamepadButton::GUIDE.int?       &&
  Event::GamepadButton::START.int?       &&
  Event::GamepadButton::LEFT_STICK.int?  &&
  Event::GamepadButton::RIGHT_STICK.int? &&
  Event::GamepadButton::L1.int?          &&
  Event::GamepadButton::R1.int?          &&
  Event::GamepadButton::UP.int?          &&
  Event::GamepadButton::DOWN.int?        &&
  Event::GamepadButton::LEFT.int?        &&
  Event::GamepadButton::RIGHT.int?
end

def constants_kinds_gamepad_axis?
  Event::GamepadAxis::DEFAULT_DEADZONE.int? &&
  Event::GamepadAxis::LEFTX.int?         &&
  Event::GamepadAxis::LEFTY.int?         &&
  Event::GamepadAxis::RIGHTX.int?        &&
  Event::GamepadAxis::RIGHTY.int?        &&
  Event::GamepadAxis::TRIGGER_LEFT.int?  &&
  Event::GamepadAxis::TRIGGER_RIGHT.int?
end

def constants_kinds_mouse_button?
  Event::MouseButton::LEFT.int?   &&
  Event::MouseButton::MIDDLE.int? &&
  Event::MouseButton::RIGHT.int?  &&
  Event::MouseButton::X1.int?     &&
  Event::MouseButton::X2.int?
end

def constants_kinds_mouse_wheel?
  Event::MouseWheel::DIRECTION_NORMAL.int? && Event::MouseWheel::DIRECTION_FLIPPED.int?
end

send_test :found_at => PATH_EVENT_SCRIPT, :within_block => :constants_kinds? do
  format = 'A %s Constant is the wrong kind!'

  failure? constants_kinds_event?,          :message => formatted_message(format, Event)
  failure? constants_kinds_keyboard?,       :message => formatted_message(format, Event::Keyboard)
  failure? constants_kinds_gamepad_button?, :message => formatted_message(format, Event::GamepadButton)
  failure? constants_kinds_gamepad_axis?,   :message => formatted_message(format, Event::GamepadAxis)
  failure? constants_kinds_mouse_button?,   :message => formatted_message(format, Event::MouseButton)
  failure? constants_kinds_mouse_wheel?,    :message => formatted_message(format, Event::MouseWheel)

  PASSING
end

# Methods Kinds Tests

def methods_kinds_event?
  Event.fetching?.bool? && Event.type.int?
end

def methods_kinds_keyboard?
  Event::Keyboard.timestamp.int? &&
  Event::Keyboard.down?.bool?    &&
  Event::Keyboard.repeat?.bool?  &&
  Event::Keyboard.key.int?
end

def methods_kinds_keyboard_device?
  Event::KeyboardDevice.timestamp.int? && Event::KeyboardDevice.which.int?
end

def methods_kinds_gamepad_device?
  Event::GamepadDevice.timestamp.int? && Event::GamepadDevice.which.int?
end

def methods_kinds_gamepad_button?
  Event::GamepadButton.timestamp.int? &&
  Event::GamepadButton.which.int?     &&
  Event::GamepadButton.button.int?    &&
  Event::GamepadButton.down?.bool?
end

def methods_kinds_gamepad_axis?
  Event::GamepadAxis.timestamp.int? &&
  Event::GamepadAxis.which.int?     &&
  Event::GamepadAxis.axis.int?      &&
  Event::GamepadAxis.value.int?
end

def methods_kinds_gamepad_touchpad?
  Event::GamepadTouchpad.timestamp.int?   &&
  Event::GamepadTouchpad.which.int?       &&
  Event::GamepadTouchpad.finger.int?      &&
  Event::GamepadTouchpad.x.float?         &&
  Event::GamepadTouchpad.y.float?         &&
  Event::GamepadTouchpad.pressure.float?
end

def methods_kinds_gamepad_sensor?
  Event::GamepadSensor.timestamp.int?        &&
  Event::GamepadSensor.timestamp_sensor.int? &&
  Event::GamepadSensor.which.int?            &&
  Event::GamepadSensor.sensor.int?           &&
  Event::GamepadSensor.data.array?
end

def methods_kinds_mouse_device?
  Event::MouseDevice.timestamp.int? && Event::MouseDevice.which.int?
end

def methods_kinds_mouse_button?
  Event::MouseButton.timestamp.int? &&
  Event::MouseButton.which.int?     &&
  Event::MouseButton.button.int?    &&
  Event::MouseButton.down?.bool?    &&
  Event::MouseButton.clicks.int?    &&
  Event::MouseButton.x.float?       &&
  Event::MouseButton.y.float?
end

def methods_kinds_mouse_motion?
  Event::MouseMotion.timestamp.int?  &&
  Event::MouseMotion.which.int?      &&
  Event::MouseMotion.button.int?     &&
  Event::MouseMotion.x.int?          &&
  Event::MouseMotion.y.int?          &&
  Event::MouseMotion.x_relative.int? &&
  Event::MouseMotion.y_relative.int?
end

def methods_kinds_mouse_wheel?
  Event::MouseWheel.timestamp.int?    &&
  Event::MouseWheel.which.int?        &&
  Event::MouseWheel.direction.int?    &&
  Event::MouseWheel.x.float?          &&
  Event::MouseWheel.y.float?          &&
  Event::MouseWheel.x_relative.float? &&
  Event::MouseWheel.y_relative.float?
end

def methods_kinds_audio_device?
  Event::AudioDevice.timestamp.int?   &&
  Event::AudioDevice.which.int?       &&
  Event::AudioDevice.recording?.bool?
end

def methods_kinds_camera_device?
  Event::CameraDevice.timestamp.int? && Event::CameraDevice.which.int?
end

send_test :found_at => PATH_EVENT_SCRIPT, :within_block => :methods_kinds? do
  format = 'An %s Method is the wrong kind!'

  failure? methods_kinds_event?,            :message => formatted_message(format, Event)
  failure? methods_kinds_keyboard?,         :message => formatted_message(format, Event::Keyboard)
  failure? methods_kinds_keyboard_device?,  :message => formatted_message(format, Event::KeyboardDevice)
  failure? methods_kinds_gamepad_device?,   :message => formatted_message(format, Event::GamepadDevice)
  failure? methods_kinds_gamepad_button?,   :message => formatted_message(format, Event::GamepadButton)
  failure? methods_kinds_gamepad_axis?,     :message => formatted_message(format, Event::GamepadAxis)
  failure? methods_kinds_gamepad_touchpad?, :message => formatted_message(format, Event::GamepadTouchpad)
  failure? methods_kinds_gamepad_sensor?,   :message => formatted_message(format, Event::GamepadSensor)
  failure? methods_kinds_mouse_device?,     :message => formatted_message(format, Event::MouseDevice)
  failure? methods_kinds_mouse_button?,     :message => formatted_message(format, Event::MouseButton)
  failure? methods_kinds_mouse_motion?,     :message => formatted_message(format, Event::MouseMotion)
  failure? methods_kinds_mouse_wheel?,      :message => formatted_message(format, Event::MouseWheel)
  failure? methods_kinds_audio_device?,     :message => formatted_message(format, Event::AudioDevice)
  failure? methods_kinds_camera_device?,    :message => formatted_message(format, Event::CameraDevice)

  PASSING
end

# Methods Values Tests

def methods_values_gamepad_sensor?
  status = FAILURE 
  data   = Event::GamepadSensor.data
  if data.size.eql?(3)
    data.each { |d| return FAILURE unless d.eql?(0.0) }

    status = PASSING
  end

  status
end

send_test :found_at => PATH_EVENT_SCRIPT, :within_block => :methods_values? do

  failure? methods_values_gamepad_sensor?, :message => 'An Event::GamepadSensor Method is the wrong value!'

  PASSING
end
