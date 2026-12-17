// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Utility Methods For Power Stats

#include "Internal.h"

PRIVATE
int GetPowerStatus(mrb_state *mrb) {
    mrb_int status = SDL_POWERSTATE_ERROR;

    status = SDL_GetPowerInfo(NULL, NULL);
    if(status == SDL_POWERSTATE_ERROR) {
        RaiseRuntimeError(mrb);
    }

    return status;
}

PRIVATE
mrb_value self_is_unknown(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_bool_value((GetPowerStatus(mrb) == SDL_POWERSTATE_UNKNOWN));
}

PRIVATE
mrb_value self_is_on_battery(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_bool_value((GetPowerStatus(mrb) == SDL_POWERSTATE_ON_BATTERY));
}

PRIVATE
mrb_value self_is_no_battery(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_bool_value((GetPowerStatus(mrb) == SDL_POWERSTATE_NO_BATTERY));
}

PRIVATE
mrb_value self_is_charging(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_bool_value((GetPowerStatus(mrb) == SDL_POWERSTATE_CHARGING));
}

PRIVATE
mrb_value self_is_charged(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_bool_value((GetPowerStatus(mrb) == SDL_POWERSTATE_CHARGED));
}

PRIVATE
int GetPowerSeconds(void) {
    int seconds = 0;

    if(SDL_GetPowerInfo(&seconds, NULL) == SDL_POWERSTATE_ERROR) {
        return SDL_POWERSTATE_ERROR;
    }

    return seconds;
}

PRIVATE
mrb_value self_seconds(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    int seconds = 0;

    seconds = GetPowerSeconds();
    if(seconds == SDL_POWERSTATE_ERROR) {
        // Sometimes SDL_POWERSTATE_ERROR is set because there is no power state, which isn't
        // necessarily and error(e.g. no battery), so it's important to double check!
        if(IsErrorSet()) {
            RaiseRuntimeError(mrb);
        }
    }

    return mrb_int_value(mrb, seconds);
}

PRIVATE
int GetPowerPercentage(void) {
    int percent = 0;

    if(SDL_GetPowerInfo(NULL, &percent) == SDL_POWERSTATE_ERROR) {
        return SDL_POWERSTATE_ERROR;
    }

    return percent;
}

PRIVATE
mrb_value self_percentage(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    int percent = 0;

    percent = GetPowerPercentage();
    if(percent == SDL_POWERSTATE_ERROR) {
        // Sometimes SDL_POWERSTATE_ERROR is set because there is no power state, which isn't
        // necessarily and error(e.g. no battery), so it's important to double check!
        if(IsErrorSet()) {
            RaiseRuntimeError(mrb);
        }
    }

    return mrb_int_value(mrb, percent);
}

PUBLIC
void DefinePowerModule(mrb_state *mrb) {
    struct RClass *power = NULL;

    SAVE_ARENA(mrb, arena_index);

    power = mrb_define_module(mrb, "Power");

    mrb_define_module_function(mrb, power, "unknown?",    self_is_unknown,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, power, "on_battery?", self_is_on_battery, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, power, "no_battery?", self_is_no_battery, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, power, "charging?",   self_is_charging,   MRB_ARGS_NONE());
    mrb_define_module_function(mrb, power, "charged?",    self_is_charged,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, power, "seconds",     self_seconds,       MRB_ARGS_NONE());
    mrb_define_module_function(mrb, power, "percentage",  self_percentage,    MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
