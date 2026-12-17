# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the Audio subsystem.

# Constants

PATH_AUDIO_RECORDER_SCRIPT = 'Audio/AudioRecorder.rb'.freeze

# Constants Tests

def constants_defined?
  constants = %w(
                  FORMAT_U8
                  FORMAT_S8
                  FORMAT_S16
                  FORMAT_S32
                  FORMAT_F32
                  FORMAT_S16LE
                  FORMAT_S16BE
                  FORMAT_S32LE
                  FORMAT_S32BE
                  FORMAT_F32LE
                  FORMAT_F32BE
                )

  constants.constants_defined? :within => AudioRecorder
end

def constants_kinds?
  AudioRecorder::FORMAT_U8.int?      &&
  AudioRecorder::FORMAT_S8.int?      &&
  AudioRecorder::FORMAT_S16.int?     &&
  AudioRecorder::FORMAT_S32.int?     &&
  AudioRecorder::FORMAT_F32.float?   &&
  AudioRecorder::FORMAT_S16LE.int?   &&
  AudioRecorder::FORMAT_S16BE.int?   &&
  AudioRecorder::FORMAT_S32LE.int?   &&
  AudioRecorder::FORMAT_S32BE.int?   &&
  AudioRecorder::FORMAT_F32LE.float? &&
  AudioRecorder::FORMAT_F32BE.float?
end

send_test :found_at => PATH_AUDIO_RECORDER_SCRIPT, :within_block => :constants? do
  failure? constants_defined?

  failure? constants_kinds?, :message => 'A AudioRecorder Constant is the wrong kind!'

  PASSING
end

# Class Methods Tests

def class_methods_defined?
  %w(ids name open).methods_defined? :within => AudioRecorder
end

def class_methods_ids?
  status = PASSING
  ids    = AudioRecorder.ids

  if ids.array?
    ids.each { |i| break unless status = i.int? }
  else
    status = FAILURE
  end

  status
end

def class_methods_name?
  status = PASSING

  AudioRecorder.ids.each do |i|
    name   = AudioRecorder.name(i)
    status = name.string? && !name.empty?
  end

  status
end

def class_methods_open?(which)
  recorder = AudioRecorder.open(which)

  begin
    status_kind = recorder.is_a?(AudioRecorder)
  ensure
    recorder.close
  end

  status_kind && recorder.closed?
end

def class_methods_open_with_block?(which)
  AudioRecorder.open(which) { |recorder| recorder.is_a?(AudioRecorder) }
end

send_test :found_at => PATH_AUDIO_RECORDER_SCRIPT, :within_block => :class_methods? do
  failure? class_methods_defined?

  failure? class_methods_ids?,  :message => 'AudioRecorder IDs testing failed!'
  failure? class_methods_name?, :message => 'A AudioRecorder name is invalid!'

  AudioRecorder.ids.each do |which|
    failure? class_methods_open?(which),            :message => 'AudioRecorder failed to be opened!'
    failure? class_methods_open_with_block?(which), :message => 'AudioRecorder failed to be opened with block!'
  end

  PASSING
end

# Instance Methods Tests

def instance_methods_defined?(recorder)
  %w(name volume volume= record).methods_defined? :within => recorder
end

def instance_methods_kinds?(recorder)
  recorder.name.string?   &&
  recorder.volume.float?  &&
  recorder.record.string?
end

def instance_methods_record?(recorder)
  status = false
  count  = 0
  limit  = 64

  simulate_main_loop do
    status = recorder.record.string?
    break if count.eql?(limit)
    count += 1
  end

  status
end

send_test :found_at => PATH_AUDIO_RECORDER_SCRIPT, :within_block => :instance_methods? do
  AudioRecorder.ids.each do |which|
    recorder = AudioRecorder.open(which)

    begin
      failure? instance_methods_defined?(recorder)

      failure? instance_methods_kinds?(recorder),  :message => 'An Instance Method is the wrong kind!'
      failure? instance_methods_record?(recorder), :message => 'AudioRecorder failed to record!'
    ensure
      recorder.close
    end
  end

  PASSING
end
