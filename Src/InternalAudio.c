// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Internal Audio Subsystem Management
#include "Internal.h"

PRIVATE bool       private_audio_disabled             = false;
PRIVATE MIX_Mixer *private_mixer                      = NULL;
PRIVATE MIX_Track *private_tracks[MIXER_COUNT_TRACKS] = {0};

// Initialization and Deinitialization Functions

PUBLIC
bool InitAudioSubsystem(bool disable) {
    SDL_AudioSpec spec = {0};

    private_audio_disabled = disable;

    if(private_audio_disabled) {
        IGNORE_RETURN SDL_SetError("Audio Mode: %s", "(disabled)");

        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());

        IGNORE_RETURN SDL_ClearError();

        return true;
    }

    if(!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        return false;
    }

    spec.channels = MIX_DEFAULT_CHANNELS;
    spec.format   = MIX_DEFAULT_FORMAT;
    spec.freq     = MIX_DEFAULT_FREQUENCY;

    if(!OpenMixer(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec)) {
        return false;
    }

    return true;
}

PUBLIC
void QuitAudioSubsystem(void) {
    CloseMixer();
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

// Internal Pointer Getters

PUBLIC
MIX_Mixer *Mixer(void) {
    if(!private_audio_disabled) {
        SDL_assert(private_mixer);
    }

    return private_mixer;
}

PUBLIC
MIX_Track **Tracks(void) {
    if(!private_audio_disabled) {
        SDL_assert(private_tracks != NULL);
    }

    return private_tracks;
}

// Mixer Functions

PUBLIC
bool OpenMixer(SDL_AudioDeviceID devid, SDL_AudioSpec *spec) {
    if(!MIX_Init()) {
        return false;
    }

    private_mixer = MIX_CreateMixerDevice(devid, spec);
    if(!private_mixer) {
        return false;
    }

    for(int i = 0;i < MIXER_COUNT_TRACKS;++i) {
        private_tracks[i] = MIX_CreateTrack(private_mixer);
        if(!private_tracks[i]) {
            return false;
        }
    }

    return true;
}

PUBLIC
void CloseMixer(void) {
    for(int i = 0;i < MIXER_COUNT_TRACKS;++i) {
        MIX_DestroyTrack(private_tracks[i]);
    }
    MIX_DestroyMixer(private_mixer);
    MIX_Quit();
}

PRIVATE SDL_INLINE
Sint64 MillisecondsToFrames(int milliseconds, int sample_rate) {
    return ((Sint64)milliseconds * sample_rate) / 1000;
}

PUBLIC
bool FadeOutTrackMixer(int track, int milliseconds) {
    SDL_AudioSpec spec = {0};

    if(!MIX_GetMixerFormat(private_mixer, &spec)) {
        return false;
    }

    if(!MIX_StopTrack(private_tracks[track],
                      MillisecondsToFrames(milliseconds, spec.freq))) {
        return false;
    }

    return true;
}

PUBLIC
bool PauseMixer(int track) {

    if(!MIX_PauseTrack(private_tracks[track])) {
        return false;
    }

    return true;
}

PUBLIC
bool ResumeMixer(int track) {

    if(!MIX_ResumeTrack(private_tracks[track])) {
        return false;
    }

    return true;
}

PUBLIC
bool StopMixer(int track) {

    if(!MIX_StopTrack(private_tracks[track], 0)) {
        return false;
    }

    return true;
}

PUBLIC
bool IsPlayingMixer(int track) {
    return MIX_TrackPlaying(private_tracks[track]);
}

PUBLIC
bool IsPausedMixer(int track) {
    return MIX_TrackPaused(private_tracks[track]);
}

PUBLIC
bool FadeOutMixer(int milliseconds) {
    SDL_AudioSpec spec = {0};

    if(!MIX_GetMixerFormat(private_mixer, &spec)) {
        return false;
    }

    if(!MIX_StopAllTracks(private_mixer,
                          MillisecondsToFrames(milliseconds, spec.freq))) {
        return false;
    }

    return true;
}

PUBLIC
bool SetVolumeTrackMixer(int track, float value) {

    if(!MIX_SetTrackGain(private_tracks[track], value)) {
        return false;
    }

    return true;
}

PUBLIC
float GetVolumeTrackMixer(int track) {
    return MIX_GetTrackGain(private_tracks[track]);
}

PUBLIC
bool SetVolumeMixer(float value) {

    if(!MIX_SetMixerGain(private_mixer, value)) {
        return false;
    }

    return true;
}

PUBLIC
float GetVolumeMixer(void) {
    return MIX_GetMixerGain(private_mixer);
}

PUBLIC
bool SetReverseStereoMixer(int track, bool enable) {
    int           chmap[2] = {0};
    SDL_AudioSpec spec     = {0};

    if(enable) {
        chmap[0] = 1;
        chmap[1] = 0;
    }
    else {
        chmap[0] = 0;
        chmap[1] = 1;
    }

    if(!MIX_GetMixerFormat(private_mixer, &spec)) {
        return false;
    }

    if(!MIX_SetTrackOutputChannelMap(private_tracks[track], chmap, spec.channels)) {
        return false;
    }

    return true;
}

PUBLIC
bool SetUnsetEffect(int track) {
    return MIX_SetTrackCookedCallback(private_tracks[track], NULL, NULL);
}

PRIVATE
void MonoCallback(void                *userdata,
                  MIX_Track           *track,
                  const SDL_AudioSpec *spec,
                  float               *pcm,
                  int                  samples) {
    UNUSED_ARGUMENT userdata;
    UNUSED_ARGUMENT track;

    if(spec->channels != 2) {
        return;
    }

    for(int i = 0; i < samples; i += 2) {
        float mono = (pcm[i] + pcm[i + 1]) * 0.5f;

        pcm[i]     = mono;
        pcm[i + 1] = mono;
    }
}

PUBLIC
bool SetMonoEffect(int track) {

    if(!MIX_SetTrackCookedCallback(private_tracks[track], MonoCallback, NULL)) {
        return false;
    }

    return true;
}

PUBLIC
bool SetPositionEffect(int track, const MIX_Point3D *position) {

    if(!MIX_SetTrack3DPosition(private_tracks[track], position)) {
        return false;
    }

    return true;
}

// Sound Functions

PUBLIC
Sound *LoadSoundFromFile(const char *path) {
    Sound        *sound = NULL;
    char         *buf   = NULL;
    SDL_IOStream *io    = NULL;
    BufferSize    size  = 0;

    buf = GetFileBuffer(path, &size);
    if(!buf) {
        return NULL;
    }

    io = SDL_IOFromMem(buf, size);
    if(!io) {
        FreeBuffer(buf);

        return NULL;
    }

    sound = MIX_LoadAudio_IO(private_mixer, io, true, false);
    if(!sound) {
        IGNORE_RETURN SDL_SetError("%s", "Unrecognized file format");

        IGNORE_RETURN SDL_CloseIO(io);

        FreeBuffer(buf);

        return NULL;
    }

    if(!SDL_CloseIO(io)) {
        FreeBuffer(buf);

        return NULL;
    }

    FreeBuffer(buf);

    return sound;
}

PUBLIC
void FreeSound(Sound *sound) {
    if(!sound) {
        return;
    }

    MIX_DestroyAudio(sound);
}

PUBLIC
bool PlaySound(Sound *sound, int track, int loops) {
    SDL_PropertiesID prop = 0;

    if(!MIX_SetTrackAudio(private_tracks[track], sound)) {
        return false;
    }

    prop = MIX_GetAudioProperties(sound);

    if(!SDL_SetNumberProperty(prop, MIX_PROP_PLAY_LOOPS_NUMBER, loops)) {
        return false;
    }

    if(!MIX_PlayTrack(private_tracks[track], prop)) {
        return false;
    }

    return true;
}

PUBLIC
bool FadeInSound(Sound *sound, int track, int loops, int milliseconds) {
    SDL_PropertiesID prop = 0;

    if(!MIX_SetTrackAudio(private_tracks[track], sound)) {
        return false;
    }

    prop = MIX_GetAudioProperties(sound);

    if(!SDL_SetNumberProperty(prop, MIX_PROP_PLAY_LOOPS_NUMBER, loops)) {
        return false;
    }

    if(!SDL_SetNumberProperty(prop, MIX_PROP_PLAY_FADE_IN_MILLISECONDS_NUMBER, milliseconds)) {
        return false;
    }

    if(!MIX_PlayTrack(private_tracks[track], prop)) {
        return false;
    }

    return true;
}
