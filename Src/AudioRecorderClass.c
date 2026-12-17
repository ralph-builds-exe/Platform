// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Represents Audio Recording Devices
#include "Internal.h"
#include "AudioRecorder.c"

// AudioRecorder Functions

PRIVATE
void DestroyAudioRecorderStream(SDL_AudioStream *stream) {
    if(!stream) {
        return;
    }

    SDL_DestroyAudioStream(stream);
}

PRIVATE
SDL_AudioStream *CreateAudioRecorderStream(SDL_AudioDeviceID which,
                                           SDL_AudioFormat   format,
                                           int               channels,
                                           int               frequency) {
    SDL_AudioStream *stream = NULL;
    SDL_AudioSpec    spec   = {0};

    spec.format   = format;
    spec.channels = channels;
    spec.freq     = frequency;

    stream = SDL_OpenAudioDeviceStream(which, &spec, NULL, NULL);
    if(!stream) {
        return NULL;
    }

    if(!SDL_ResumeAudioStreamDevice(stream)) {
        return NULL;
    }

    return stream;
}

// Audio Subsystem

PRIVATE
mrb_value self_ids(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_AudioDeviceID *ids   = NULL;
    int                count = 0;
    mrb_value          array = {0};

    ids = SDL_GetAudioRecordingDevices(&count);
    if(!ids) {
        RaiseRuntimeError(mrb);
    }

    array = mrb_ary_new_capa(mrb, count);

    for(int i = 0;i < count;++i) {
        mrb_ary_push(mrb, array, mrb_int_value(mrb, ids[i]));
    }

    FreeBuffer(ids);

    return array;
}

PRIVATE
mrb_value self_name(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int     which = 0;
    const char *name  = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "i", &which);

    name = SDL_GetAudioDeviceName(which);
    if(!name) {
        RaiseRuntimeError(mrb);
    }

    return mrb_str_new_cstr(mrb, name);
}

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_AudioStream *stream    = NULL;
    mrb_int          which     = 0;
    mrb_int          format    = SDL_AUDIO_S16;
    mrb_int          channels  = 2;
    mrb_int          frequency = 44100;
    const char      *name      = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "i|iii", &which, &format, &channels, &frequency);

    stream = CreateAudioRecorderStream(which, format, channels, frequency);
    if(!stream) {
        RaiseRuntimeError(mrb);
    }

    name = SDL_GetAudioDeviceName(which);
    if(!name) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariable(mrb, self, "@name", mrb_str_new_cstr(mrb, name));

    SetInstanceVariable(mrb, self, "@is_closed", mrb_nil_value());

    DATA_PTR(self) = stream;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {

    IGNORE_RETURN SDL_SetError("AudioRecorder cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}

PRIVATE
mrb_value close(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;

    DestroyAudioRecorderStream(DATA_PTR(self));

    DATA_PTR(self) = NULL;

    SetInstanceVariable(mrb, self, "@is_closed", mrb_true_value());

    return mrb_nil_value();
}

PRIVATE
mrb_value is_closed(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@is_closed");
}

PRIVATE
mrb_value name(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@name");
}

PRIVATE
mrb_value record(mrb_state *mrb, mrb_value self) {
    int       got           = 0;
    const int buffer_length = 4096;
    char      buffer[buffer_length];

    got = SDL_GetAudioStreamData(DATA_PTR(self), buffer, buffer_length);
    if(got == -1) {
        RaiseRuntimeError(mrb);
    }

    // Got no audio this time? Return an empty string.
    if(got == 0) {
        return mrb_str_new_cstr(mrb, "");
    }

    return mrb_str_new(mrb, buffer, got);
}

PRIVATE
mrb_value set_volume(mrb_state *mrb, mrb_value self) {
    mrb_float vol = 0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &vol);

    if(!SDL_SetAudioStreamGain(DATA_PTR(self), vol)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, vol);
}

PRIVATE
mrb_value get_volume(mrb_state *mrb, mrb_value self) {
    return mrb_float_value(mrb, SDL_GetAudioStreamGain(DATA_PTR(self)));
}

PUBLIC
void DefineAudioRecorderClass(mrb_state *mrb) {
    struct RClass *recorder = NULL;

    SAVE_ARENA(mrb, arena_index);

    recorder = mrb_define_class(mrb, "AudioRecorder", mrb->object_class);

    mrb_define_const(mrb, recorder, "FORMAT_U8",    mrb_int_value   (mrb, SDL_AUDIO_U8));
    mrb_define_const(mrb, recorder, "FORMAT_S8",    mrb_int_value   (mrb, SDL_AUDIO_S8));
    mrb_define_const(mrb, recorder, "FORMAT_S16",   mrb_int_value   (mrb, SDL_AUDIO_S16));
    mrb_define_const(mrb, recorder, "FORMAT_S32",   mrb_int_value   (mrb, SDL_AUDIO_S32));
    mrb_define_const(mrb, recorder, "FORMAT_F32",   mrb_float_value (mrb, SDL_AUDIO_F32));
    mrb_define_const(mrb, recorder, "FORMAT_S16LE", mrb_int_value   (mrb, SDL_AUDIO_S16LE));
    mrb_define_const(mrb, recorder, "FORMAT_S16BE", mrb_int_value   (mrb, SDL_AUDIO_S16BE));
    mrb_define_const(mrb, recorder, "FORMAT_S32LE", mrb_int_value   (mrb, SDL_AUDIO_S32LE));
    mrb_define_const(mrb, recorder, "FORMAT_S32BE", mrb_int_value   (mrb, SDL_AUDIO_S32BE));
    mrb_define_const(mrb, recorder, "FORMAT_F32LE", mrb_float_value (mrb, SDL_AUDIO_F32LE));
    mrb_define_const(mrb, recorder, "FORMAT_F32BE", mrb_float_value (mrb, SDL_AUDIO_F32BE));

    mrb_define_class_method(mrb, recorder, "ids",  self_ids,  MRB_ARGS_NONE());
    mrb_define_class_method(mrb, recorder, "name", self_name, MRB_ARGS_REQ(1));

    mrb_define_method(mrb, recorder, "initialize",      initialize,      MRB_ARGS_REQ(1)|MRB_ARGS_OPT(3));
    mrb_define_method(mrb, recorder, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, recorder, "close",           close,           MRB_ARGS_NONE());
    mrb_define_method(mrb, recorder, "closed?",         is_closed,       MRB_ARGS_NONE());
    mrb_define_method(mrb, recorder, "record",          record,          MRB_ARGS_NONE());
    mrb_define_method(mrb, recorder, "name",            name,            MRB_ARGS_NONE());
    mrb_define_method(mrb, recorder, "volume=",         set_volume,      MRB_ARGS_REQ(1));
    mrb_define_method(mrb, recorder, "volume",          get_volume,      MRB_ARGS_NONE());

    IGNORE_RETURN mrb_load_irep(mrb, AudioRecorder_symbol);

    RESTORE_ARENA(mrb, arena_index);
}
