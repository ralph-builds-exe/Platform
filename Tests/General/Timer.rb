# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_TIMER_SCRIPT = 'General/Timer.rb'.freeze

def constants_defined?
  constants = %w(ABSURD_FPS)

  constants.constants_defined? :within => Timer
end

def constants_kinds?
  Timer::ABSURD_FPS.int?
end

def constants_values?
  Timer::ABSURD_FPS.eql?(2000000)
end

send_test :found_at => PATH_TIMER_SCRIPT, :within_block => :constants? do
  failure? constants_defined?

  format = 'A Constant is the wrong %s!'

  failure? constants_kinds?,  :message => formatted_message(format, 'kind')
  failure? constants_values?, :message => formatted_message(format, 'value')

  PASSING
end

# Class Methods Tests

def class_methods_defined?
  methods = %w(
                wait
                ticks
                counter
                frequency
                benchmark
              )

  methods.methods_defined? :within => Timer
end

def class_methods_kinds?
  Timer.wait(0).nil?     &&
  Timer.ticks.int?       &&
  Timer.counter.int?     &&
  Timer.frequency.int?   &&
  Timer.benchmark{}.int?
end

def class_methods_benchmark_value?
  # Timer.wait, Timer.counter, and Timer.frequency are all tested here.
  seconds = Timer.benchmark { Timer.wait(1000) }

  seconds.eql?(1)
end

def class_methods_ticks_value?
  previous = 0
  current  = 0
  status   = nil

  simulate_main_loop do
    current = Timer.ticks
    status  = current.greater_than?(previous)
    break if status
    previous = current
  end

  status
end

def class_methods_values?
  class_methods_benchmark_value? && class_methods_ticks_value?
end

send_test :found_at => PATH_TIMER_SCRIPT, :within_block => :class_methods? do
  failure? class_methods_defined?

  format = 'A Class Method is the wrong %s!'

  failure? class_methods_kinds?,  :message => formatted_message(format, 'kind')
  failure? class_methods_values?, :message => formatted_message(format, 'value')

  PASSING
end

# Instance Methods Tests

def instance_methods_defined?
  timer = Timer.new

  methods = %w(
                start_ticks
                paused_ticks
                start
                stop
                pause
                resume
                ticks
                average_fps
                counted_frames
                counted_frames=
              )

  methods.methods_defined? :within => timer
end

def instance_methods_kinds?
  timer = Timer.new

  timer.is_a?(Timer)          &&
  timer.start.bool?              &&
  timer.stop.bool?               &&
  timer.pause.bool?              &&
  timer.resume.bool?             &&
  timer.ticks.int?               &&
  timer.counted_frames.int?      &&
  timer.counted_frames=(10).int? &&
  timer.start_ticks.int?         &&
  timer.paused_ticks.int?        &&
  timer.average_fps.float? || timer.average_fps.int?
end

def simulate_main_loop_with_timer(timer)
  while true
    Input.update

    begin
      Renderer.refresh
    rescue
      break
    end

    yield

    begin
      Renderer.draw
    rescue
      break
    end

    timer.counted_frames += 1
  end
end

def instance_methods_values?
  Log.warn("Running: instance_methods_values? within #{PATH_TIMER_SCRIPT}, this could take a while...\n")

  timer      = Timer.new
  status     = nil
  count      = 0
  limit      = 127
  ticks_base = 1000

  Window.show

  # Start Timer and calculate the average fps.

  status = timer.start.eql?(true) && timer.start_ticks.greater_than?(ticks_base)

  if status
    simulate_main_loop_with_timer(timer) do
      status = timer.average_fps.to_i.greater_than?(24)
      break if count.eql?(limit)
      count += 1
    end
  end

  # Pause Timer and see if the timer is still ticking(it shouldn't be.)
  if status
    count    = 0
    previous = 0
    current  = 0

    status = timer.pause.eql?(true) && timer.paused_ticks.greater_than?(ticks_base)

    simulate_main_loop_with_timer(timer) do
      current = timer.ticks
      status  = current.eql?(previous)
      break if count.eql?(limit)
      count += 1
      previous = current
    end
  end

  # Resume Timer, it should be ticking this time.

  if status
    count    = 0
    previous = 0
    current  = 0

    status = timer.resume.eql?(true) && timer.paused_ticks.eql?(0)

    simulate_main_loop_with_timer(timer) do
      current = timer.ticks
      status  = current.greater_than?(previous)
      break if count.eql?(limit)
      count += 1
      previous = current
    end
  end

  # Stop Timer

  if status
    status = timer.stop.eql?(false) && timer.start_ticks.eql?(0)
  end

  Window.hide

  status
end

send_test :found_at => PATH_TIMER_SCRIPT, :within_block => :instance_methods? do
  failure? instance_methods_defined?

  format = 'An Instance Method is the wrong %s!'

  failure? instance_methods_kinds?,  :message => formatted_message(format, 'kind')
  failure? instance_methods_values?, :message => formatted_message(format, 'value')

  PASSING
end
