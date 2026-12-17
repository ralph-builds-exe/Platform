// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Event Queue for gamepad axes inputs.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gaxis.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gaxis.which);
}

PRIVATE
mrb_value self_get_axis(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gaxis.axis);
}

PRIVATE
mrb_value self_get_value(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gaxis.value);
}

PUBLIC
void DefineGamepadAxisModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *gamepad_axis   = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    gamepad_axis   = mrb_define_module_under(mrb, external_event, "GamepadAxis");

    mrb_define_const(mrb, gamepad_axis, "DEFAULT_DEADZONE", mrb_int_value(mrb, 8000));
    mrb_define_const(mrb, gamepad_axis, "LEFTX",            mrb_int_value(mrb, SDL_GAMEPAD_AXIS_LEFTX));
    mrb_define_const(mrb, gamepad_axis, "LEFTY",            mrb_int_value(mrb, SDL_GAMEPAD_AXIS_LEFTY));
    mrb_define_const(mrb, gamepad_axis, "RIGHTX",           mrb_int_value(mrb, SDL_GAMEPAD_AXIS_RIGHTX));
    mrb_define_const(mrb, gamepad_axis, "RIGHTY",           mrb_int_value(mrb, SDL_GAMEPAD_AXIS_RIGHTY));
    mrb_define_const(mrb, gamepad_axis, "TRIGGER_LEFT",     mrb_int_value(mrb, SDL_GAMEPAD_AXIS_LEFT_TRIGGER));
    mrb_define_const(mrb, gamepad_axis, "TRIGGER_RIGHT",    mrb_int_value(mrb, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));

    mrb_define_module_function(mrb, gamepad_axis, "timestamp", self_get_timestamp, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_axis, "which",     self_get_which,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_axis, "axis",      self_get_axis,      MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_axis, "value",     self_get_value,     MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
