# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the Audio subsystem.

PATH_SOUND_SCRIPT = 'Audio/Sound.rb:'
PATH_TRACK_1      = 'Vocals.wav'
PATH_TRACK_2      = 'Drums.wav'
PATH_AUDIO        = 'stereo-test.wav'

# Mixer Tests: The Mixer Module is mixed into the Sound class; and can be mixed into others potentially.

def mixer_constants_defined?
  constants = %w(
                  DEFAULT_FREQUENCY
                  DEFAULT_FORMAT
                  DEFAULT_CHANNELS
                  DEFAULT_VOLUME
                  COUNT_TRACKS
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

  constants.constants_defined? :within => Mixer
end

def mixer_constants_kinds?
  Mixer::DEFAULT_FREQUENCY.int? &&
  Mixer::DEFAULT_FORMAT.int?    &&
  Mixer::DEFAULT_CHANNELS.int?  &&
  Mixer::DEFAULT_VOLUME.float?  &&
  Mixer::COUNT_TRACKS.int?      &&
  Mixer::FORMAT_U8.int?         &&
  Mixer::FORMAT_S8.int?         &&
  Mixer::FORMAT_S16.int?        &&
  Mixer::FORMAT_S32.int?        &&
  Mixer::FORMAT_F32.float?      &&
  Mixer::FORMAT_S16LE.int?      &&
  Mixer::FORMAT_S16BE.int?      &&
  Mixer::FORMAT_S32LE.int?      &&
  Mixer::FORMAT_S32BE.int?      &&
  Mixer::FORMAT_F32LE.float?    &&
  Mixer::FORMAT_F32BE.float?
end

def mixer_methods_defined?
  methods = %w(reopen stop fadeout volume volume=)

  methods.methods_defined? :within => Mixer
end

send_test :found_at => PATH_SOUND_SCRIPT, :within_block => :mixer? do
  failure? mixer_constants_defined?

  failure? mixer_constants_kinds?, :message => 'A Constant is the wrong kind!'

  failure? mixer_methods_defined?

  PASSING
end

# Sound Test

def sound_constants_defined?
  constants = %w(PLAY_ONCE PLAY_INFINITE)

  constants.constants_defined? :within => Sound
end

def sound_constants_kinds?
  Sound::PLAY_ONCE.int? && Sound::PLAY_INFINITE.int?
end

def sound_instance_methods_defined?
  sound = Sound.new(PATH_AUDIO)

  methods = %w(volume volume= track track= play fadein fadeout)

  methods.methods_defined? :within => sound
end

def sound_instance_methods_kinds?
  sound = Sound.new(PATH_AUDIO)

  sound.is_a?(Sound)                           &&
  sound.volume.float?                          &&
  sound.track.int?                             &&
  sound.play.nil?                              &&
  sound.fadein.nil?                            &&
  sound.fadeout(0).nil?                        &&
  sound.pause.nil?                             &&
  sound.resume.nil?                            &&
  sound.stop.nil?                              &&
  sound.playing?.bool?                         &&
  sound.paused?.bool?                          &&
  sound.reverse_stereo.nil?                    &&
  sound.location(Location.new).is_a?(Location) &&
  sound.unset.nil?                             &&
  sound.mono.nil?
end

def sound_clone?(sound)
  recover? { sound.clone }
end

def sound_volume?(sound)
  sound.volume = 0

  sound.volume.eql?(0.0)
end

def sound_play_once?(sound)
  count       = 0
  max         = 1
  status_play = false
  status_stop = false

  sound.play(Sound::PLAY_ONCE)

  simulate_main_loop do
    status_play = sound.playing?
    count += 1
    break if count >= max
  end

  sound.stop
  status_stop = sound.playing?

  status_play && !status_stop
end

def sound_pause?(sound)
  count         = 0
  max           = 1
  status_pause  = false
  status_resume = false

  sound.play
  sound.pause

  simulate_main_loop do
    status_pause = sound.paused?
    count += 1
    break if count >= max
  end

  sound.resume

  count = 0

  simulate_main_loop do
    status_resume = sound.playing?
    count += 1
    break if count >= max
  end

  sound.stop

  status_pause && status_resume
end

def sound_track?
  sound_vocals = Sound.new(PATH_TRACK_1)
  sound_drums  = Sound.new(PATH_TRACK_2)

  sound_vocals.track = 0
  sound_drums.track  = 1

  sound_vocals.track.eql?(0) && sound_drums.track.eql?(1)
end

send_test :found_at => PATH_SOUND_SCRIPT, :within_block => :sound? do
  failure? sound_constants_defined?

  failure? sound_constants_kinds?, :message => 'A Sound is the wrong kind!'

  failure? sound_instance_methods_defined?

  failure? sound_instance_methods_kinds?, :message => 'A Sound is the wrong kind!'

  sound = Sound.new(PATH_AUDIO)

  failure? sound_clone?(sound),     :message => 'Sound should not successfully clone!'
  failure? sound_volume?(sound),    :message => 'Sound volume property test failed!'
  failure? sound_play_once?(sound), :message => 'Sound failed to play once!'
  failure? sound_pause?(sound),     :message => 'Sound failed to be paused once!'
  failure? sound_track?,            :message => 'Sound track property test failed!'

  PASSING
end
