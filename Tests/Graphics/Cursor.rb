# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: A test for the Cursor object.

# Constants

PATH_CURSOR_SCRIPT = 'Graphics/Cursor.rb'.freeze

# Shared Tests: These test can be shared between many different test blocks, but don't have to be.

def instance_variables_defined?
  cursor = Cursor.new

  %w(show hide hidden?).methods_defined? :within => cursor
end

def clone?
  recover? { Cursor.new.clone }
end

# Constants Tests

def constants_defined?
  %w(
      DEFAULT
      TEXT
      WAIT
      CROSSHAIR
      PROGRESS
      NWSE_RESIZE
      EW_RESIZE
      NS_RESIZE
      MOVE
      NOT_ALLOWED
      POINTER
      NW_RESIZE
      N_RESIZE
      NE_RESIZE
      E_RESIZE
      SE_RESIZE
      S_RESIZE
      SW_RESIZE
      W_RESIZE
    ).constants_defined? :within => Cursor
end

def constants_kinds?
  Cursor::DEFAULT.int?     &&
  Cursor::TEXT.int?        &&
  Cursor::WAIT.int?        &&
  Cursor::CROSSHAIR.int?   &&
  Cursor::PROGRESS.int?    &&
  Cursor::NWSE_RESIZE.int? &&
  Cursor::EW_RESIZE.int?   &&
  Cursor::NS_RESIZE.int?   &&
  Cursor::MOVE.int?        &&
  Cursor::NOT_ALLOWED.int? &&
  Cursor::POINTER.int?     &&
  Cursor::NW_RESIZE.int?   &&
  Cursor::N_RESIZE.int?    &&
  Cursor::NE_RESIZE.int?   &&
  Cursor::E_RESIZE.int?    &&
  Cursor::SE_RESIZE.int?   &&
  Cursor::S_RESIZE.int?    &&
  Cursor::SW_RESIZE.int?   &&
  Cursor::W_RESIZE.int?
end

send_test :found_at => PATH_CURSOR_SCRIPT, :within_block => :constants? do
  failure? constants_defined?

  failure? constants_kinds?, :message => formatted_message('A Constant under %s is returning the wrong kind!', Cursor)

  PASSING
end

# System Cursor Tests

def system_cursor_each?
  [
    Cursor::DEFAULT,
    Cursor::TEXT,
    Cursor::WAIT,
    Cursor::CROSSHAIR,
    Cursor::PROGRESS,
    Cursor::NWSE_RESIZE,
    Cursor::EW_RESIZE,
    Cursor::NS_RESIZE,
    Cursor::MOVE,
    Cursor::NOT_ALLOWED,
    Cursor::POINTER,
    Cursor::NW_RESIZE,
    Cursor::N_RESIZE,
    Cursor::NE_RESIZE,
    Cursor::E_RESIZE,
    Cursor::SE_RESIZE,
    Cursor::S_RESIZE,
    Cursor::SW_RESIZE,
    Cursor::W_RESIZE,
  ].each do |which|
    return FAILURE unless Cursor.new(which).is_a?(Cursor)
  end

  PASSING
end

def system_cursor_visibility?
  cursor = Cursor.new

  # It should be shown by default.
  return FAILURE if cursor.hidden?

  cursor.hide

  return FAILURE unless cursor.hidden?

  cursor.show

  return FAILURE if cursor.hidden?

  PASSING
end

send_test :found_at => PATH_CURSOR_SCRIPT, :within_block => :system_cursor? do
  # Shared Tests: These are happening here because this gets called before the :custom_cursor block.
  # These can be called in that block too, but doesn't have to be.

  failure? instance_variables_defined?
  failure? clone?, :message => 'The Cursor is expected to fail if cloned!'

  # System Cursor Tests

  failure? system_cursor_each?,       :message => 'Failed to create a Cursor object!'
  failure? system_cursor_visibility?, :message => 'Visibility test failed!'

  PASSING
end

# Custom Cursor Tests

def custom_cursor_each?
  [IMAGE_BMP, IMAGE_PNG].each { |which| return FAILURE unless Cursor.new(which).is_a?(Cursor) }

  PASSING
end

def custom_cursor_visibility?
  cursor = Cursor.new(IMAGE_BMP)

  # It should be shown by default.
  return FAILURE if cursor.hidden?

  cursor.hide

  return FAILURE unless cursor.hidden?

  cursor.show

  return FAILURE if cursor.hidden?

  PASSING
end

send_test :found_at => PATH_CURSOR_SCRIPT, :within_block => :custom_cursor? do
  failure? custom_cursor_each?,       :message => 'The Cursor is expected to fail if cloned!'
  failure? custom_cursor_visibility?, :message => 'Visibility test failed!'

  PASSING
end
