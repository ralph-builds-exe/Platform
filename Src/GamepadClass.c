// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Represents Gamepad Devices
#include "Internal.h"
#include "Gamepad.c"

#define GAMEPAD_ADD_MAPPING_FAILED  -1
#define GAMEPAD_ADD_MAPPING_UPDATED 0
#define GAMEPAD_ADD_MAPPING_ADDED   1

// Gamepad Class Functions

PRIVATE SDL_INLINE
bool GamepadHas(SDL_Gamepad *gamepad, const char *name) {
    SDL_PropertiesID id = 0;

    id = SDL_GetGamepadProperties(gamepad);
    if(id == 0) {
        return false;
    }

    return SDL_GetBooleanProperty(id, name, false);
}

// Inputs Subsystem

PRIVATE
mrb_value self_ids(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_JoystickID *ids   = NULL;
    int             count = 0;
    mrb_value       array = {0};

    ids = SDL_GetJoysticks(&count);
    if(!ids) {
        RaiseRuntimeError(mrb);
    }

    array = mrb_ary_new_capa(mrb, count);

    for(int i = 0;i < count;++i) {
        if(SDL_IsGamepad(ids[i])) {
            mrb_ary_push(mrb, array, mrb_int_value(mrb, ids[i]));
        }
    }

    FreeBuffer(ids);

    return array;
}

PRIVATE
mrb_value self_name(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int id = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &id);

    return mrb_str_new_cstr(mrb, SDL_GetGamepadNameForID(id));
}

PRIVATE
mrb_value self_add_mapping(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value mapping = {0};
    mrb_sym   sym     = 0;
    int       status  = 0;

    IGNORE_RETURN mrb_get_args(mrb, "S", &mapping);

    status = SDL_AddGamepadMapping(mrb_str_to_cstr(mrb, mapping));
    if(status == GAMEPAD_ADD_MAPPING_FAILED) {
        RaiseRuntimeError(mrb);
    }

    switch(status) {
        case GAMEPAD_ADD_MAPPING_UPDATED:
            sym = mrb_intern_lit(mrb, "updated");
            break;
        case GAMEPAD_ADD_MAPPING_ADDED:
            sym = mrb_intern_lit(mrb, "added");
            break;
    }

    return mrb_symbol_value(sym);
}

PRIVATE
mrb_value self_reload_mappings(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_ReloadGamepadMappings()) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    SDL_Gamepad *gamepad = NULL;
    mrb_int      which   = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &which);

    gamepad = SDL_OpenGamepad(which);
    if(!gamepad) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariable(mrb, self, "@is_closed", mrb_nil_value());

    SetInstanceVariable(mrb, self, "@id", mrb_int_value(mrb, which));

    DATA_PTR(self) = gamepad;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {

    IGNORE_RETURN SDL_SetError("Gamepad cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}

PRIVATE
mrb_value close(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    SDL_CloseGamepad(DATA_PTR(self));

    DATA_PTR(self) = NULL;

    SetInstanceVariable(mrb, self, "@is_closed", mrb_true_value());

    return mrb_nil_value();
}

PRIVATE
mrb_value is_closed(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@is_closed");
}

PUBLIC
mrb_value name(mrb_state *mrb, mrb_value self) {
    return mrb_str_new_cstr(mrb, SDL_GetGamepadName(DATA_PTR(self)));
}

PRIVATE
mrb_value has_rumble(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(GamepadHas(DATA_PTR(self), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN));
}

PRIVATE
mrb_value rumble(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int low_frequency  = 0;
    mrb_int high_frequency = 0;
    mrb_int duration       = 0;

    IGNORE_RETURN mrb_get_args(mrb, "iii", &low_frequency, &high_frequency, &duration);

    if(!SDL_RumbleGamepad(DATA_PTR(self), low_frequency, high_frequency, duration)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value has_rumble_triggers(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(GamepadHas(DATA_PTR(self), SDL_PROP_GAMEPAD_CAP_TRIGGER_RUMBLE_BOOLEAN));
}

PRIVATE
mrb_value rumble_triggers(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int left     = 0;
    mrb_int right    = 0;
    mrb_int duration = 0;

    IGNORE_RETURN mrb_get_args(mrb, "iii", &left, &right, &duration);

    if(!SDL_RumbleGamepadTriggers(DATA_PTR(self), left, right, duration)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value has_led(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(GamepadHas(DATA_PTR(self), SDL_PROP_GAMEPAD_CAP_PLAYER_LED_BOOLEAN));
}

PRIVATE
mrb_value led(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int r = 0;
    mrb_int g = 0;
    mrb_int b = 0;

    IGNORE_RETURN mrb_get_args(mrb, "iii", &r, &g, &b);

    if(!SDL_SetGamepadLED(DATA_PTR(self), r, g, b)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value power_state(mrb_state *mrb, mrb_value self) {
    return mrb_int_value(mrb, SDL_GetGamepadPowerInfo(DATA_PTR(self), NULL));
}

PRIVATE
mrb_value percentage(mrb_state *mrb, mrb_value self) {
    int count = 0;

    IGNORE_RETURN SDL_GetGamepadPowerInfo(DATA_PTR(self), &count);

    return mrb_int_value(mrb, count);
}

PRIVATE
mrb_value is_connected(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;

    return mrb_bool_value(SDL_GamepadConnected(DATA_PTR(self)));
}

PRIVATE
mrb_value connection_state(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_JoystickConnectionState state = SDL_JOYSTICK_CONNECTION_UNKNOWN;

    state = SDL_GetGamepadConnectionState(DATA_PTR(self));
    if(state == SDL_JOYSTICK_CONNECTION_INVALID) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, state);
}

PRIVATE
mrb_value get_mapping(mrb_state *mrb, mrb_value self) {
    char      *internal_mapping = NULL;
    mrb_value  external_mapping = {0};

    internal_mapping = SDL_GetGamepadMapping(DATA_PTR(self));
    external_mapping = mrb_str_new_cstr(mrb, internal_mapping);

    FreeBuffer(internal_mapping);

    return external_mapping;
}

PRIVATE
mrb_value set_mapping(mrb_state *mrb, mrb_value self) {
    mrb_value mapping = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &mapping);

    if(!SDL_SetGamepadMapping(GetInstanceVariableInt(mrb, self, "@id"),
                              mrb_str_to_cstr(mrb, mapping))) {
        RaiseRuntimeError(mrb);
    }

    return mapping;
}

PRIVATE
mrb_value guid(mrb_state *mrb, mrb_value self) {
    char string[33] = {0};

    GUIDToString(SDL_GetGamepadGUIDForID(GetInstanceVariableInt(mrb, self, "@id")),
                 string,
                 sizeof(string));

    return mrb_str_new_cstr(mrb, string);
}

PUBLIC
void DefineGamepadClass(mrb_state *mrb) {
    struct RClass *gamepad = NULL;

    SAVE_ARENA(mrb, arena_index);

    gamepad = mrb_define_class(mrb, "Gamepad", mrb->object_class);

    mrb_define_const(mrb, gamepad, "RUMBLE_MAX",            mrb_int_value(mrb, 65535));
    mrb_define_const(mrb, gamepad, "RUMBLE_MIN",            mrb_int_value(mrb, 0));
    mrb_define_const(mrb, gamepad, "POWERSTATE_UNKNOWN",    mrb_int_value(mrb, SDL_POWERSTATE_UNKNOWN));
    mrb_define_const(mrb, gamepad, "POWERSTATE_ON_BATTERY", mrb_int_value(mrb, SDL_POWERSTATE_ON_BATTERY));
    mrb_define_const(mrb, gamepad, "POWERSTATE_NO_BATTERY", mrb_int_value(mrb, SDL_POWERSTATE_NO_BATTERY));
    mrb_define_const(mrb, gamepad, "POWERSTATE_CHARGING",   mrb_int_value(mrb, SDL_POWERSTATE_CHARGING));
    mrb_define_const(mrb, gamepad, "POWERSTATE_CHARGED",    mrb_int_value(mrb, SDL_POWERSTATE_CHARGED));
    mrb_define_const(mrb, gamepad, "CONNECTION_UNKNOWN",    mrb_int_value(mrb, SDL_JOYSTICK_CONNECTION_UNKNOWN));
    mrb_define_const(mrb, gamepad, "CONNECTION_WIRED",      mrb_int_value(mrb, SDL_JOYSTICK_CONNECTION_WIRED));
    mrb_define_const(mrb, gamepad, "CONNECTION_WIRELESS",   mrb_int_value(mrb, SDL_JOYSTICK_CONNECTION_WIRELESS));

    mrb_define_class_method(mrb, gamepad, "ids",             self_ids,             MRB_ARGS_NONE());
    mrb_define_class_method(mrb, gamepad, "name",            self_name,            MRB_ARGS_REQ(1));
    mrb_define_class_method(mrb, gamepad, "add_mapping",     self_add_mapping,     MRB_ARGS_REQ(1));
    mrb_define_class_method(mrb, gamepad, "reload_mappings", self_reload_mappings, MRB_ARGS_NONE());

    mrb_define_method(mrb, gamepad, "initialize",       initialize,          MRB_ARGS_REQ(1));
    mrb_define_method(mrb, gamepad, "initialize_copy",  initialize_copy,     MRB_ARGS_REQ(1));
    mrb_define_method(mrb, gamepad, "close",            close,               MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "closed?",          is_closed,           MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "name",             name,                MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "rumble?",          has_rumble,          MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "rumble",           rumble,              MRB_ARGS_REQ(3));
    mrb_define_method(mrb, gamepad, "rumble_triggers?", has_rumble_triggers, MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "rumble_triggers",  rumble_triggers,     MRB_ARGS_REQ(3));
    mrb_define_method(mrb, gamepad, "led?",             has_led,             MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "led",              led,                 MRB_ARGS_REQ(3));
    mrb_define_method(mrb, gamepad, "power_state",      power_state,         MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "percentage",       percentage,          MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "connected?",       is_connected,        MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "connection_state", connection_state,    MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "mapping",          get_mapping,         MRB_ARGS_NONE());
    mrb_define_method(mrb, gamepad, "mapping=",         set_mapping,         MRB_ARGS_REQ(1));
    mrb_define_method(mrb, gamepad, "guid",             guid,                MRB_ARGS_NONE());

    IGNORE_RETURN mrb_load_irep(mrb, Gamepad_symbol);

    RESTORE_ARENA(mrb, arena_index);
}
