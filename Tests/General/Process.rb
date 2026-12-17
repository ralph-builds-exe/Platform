# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_PROCESS_SCRIPT = 'General/Process.rb'.freeze
PROCESS_OUTPUT      = "Process Test!\n".freeze
PROCESS_COMMAND     = ['./cmd'].freeze

# Class Methods Tests

def class_methods_defined?
  methods = %w(open)

  methods.methods_defined? :within => Process
end

send_test :found_at => PATH_PROCESS_SCRIPT, :within_block => :class_methods? do
  failure? class_methods_defined?

  PASSING
end

# Process Tests

def process_opens?
  process = Process.open(PROCESS_COMMAND)

  status_open = process.is_a?(Process)

  if status_open
    process.close
  else
    return FAILURE
  end

  status_close = process.closed?

  status_open && status_close
end

def process_opens_with_io_keyword?
  # If false

  process = Process.open(PROCESS_COMMAND, io: false)

  status_open_false = process.is_a?(Process)

  if status_open_false
    process.close
  else
    return FAILURE
  end

  status_close_false = process.closed?

  # If true

  process = Process.open(PROCESS_COMMAND, io: true)

  status_open_true = process.is_a?(Process)

  if status_open_true
    process.close
  else
    return FAILURE
  end

  status_close_true = process.closed?

  # Results

  status_open_false && status_close_false &&
  status_open_true  && status_close_true
end

def process_opens_with_block?
  Process.open(PROCESS_COMMAND) { |process| process.is_a?(Process) }
end

def process_instance_methods_defined?
  status  = FAILURE
  process = Process.open(PROCESS_COMMAND)

  begin
    status = %w(close closed? stop read exit_code wait).methods_defined? :within => process
  ensure
    process.close
  end

  status
end

def process_instance_methods_output?
  process = Process.open(PROCESS_COMMAND, io: true)

  begin
    output = process.read
    status = output.string? && output.eql?(PROCESS_OUTPUT)
  ensure
    process.close
  end

  status
end

send_test :found_at => PATH_PROCESS_SCRIPT, :within_block => :process do
  failure? process_opens?,                 :message => 'Process failed to open!'
  failure? process_opens_with_io_keyword?, :message => 'Process with ":io" the keyword argument failed to open!'
  failure? process_opens_with_block?, :message => 'Process with ":io" the keyword argument failed to open!'

  failure? process_instance_methods_defined?

  failure? process_instance_methods_output?, :message => 'Process output test failed!'

  PASSING
end
