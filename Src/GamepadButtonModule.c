// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Event Queue for gamepad button inputs.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gbutton.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gbutton.which);
}

PRIVATE
mrb_value self_get_button(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gbutton.button);
}

PRIVATE
mrb_value self_is_down(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(private_event->gbutton.down);
}

PUBLIC
void DefineGamepadButtonModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *gamepad_button = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    gamepad_button = mrb_define_module_under(mrb, external_event, "GamepadButton");

    mrb_define_const(mrb, gamepad_button, "S",           mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_SOUTH));
    mrb_define_const(mrb, gamepad_button, "E",           mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_EAST));
    mrb_define_const(mrb, gamepad_button, "W",           mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_WEST));
    mrb_define_const(mrb, gamepad_button, "N",           mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_NORTH));
    mrb_define_const(mrb, gamepad_button, "BACK",        mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_BACK));
    mrb_define_const(mrb, gamepad_button, "GUIDE",       mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_GUIDE));
    mrb_define_const(mrb, gamepad_button, "START",       mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_START));
    mrb_define_const(mrb, gamepad_button, "LEFT_STICK",  mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_LEFT_STICK));
    mrb_define_const(mrb, gamepad_button, "RIGHT_STICK", mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_RIGHT_STICK));
    mrb_define_const(mrb, gamepad_button, "L1",          mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER));
    mrb_define_const(mrb, gamepad_button, "R1",          mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER));
    mrb_define_const(mrb, gamepad_button, "UP",          mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_DPAD_UP));
    mrb_define_const(mrb, gamepad_button, "DOWN",        mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_DPAD_DOWN));
    mrb_define_const(mrb, gamepad_button, "LEFT",        mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_DPAD_LEFT));
    mrb_define_const(mrb, gamepad_button, "RIGHT",       mrb_int_value(mrb, SDL_GAMEPAD_BUTTON_DPAD_RIGHT));

    mrb_define_module_function(mrb, gamepad_button, "timestamp", self_get_timestamp, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_button, "which",     self_get_which,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_button, "button",    self_get_button,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_button, "down?",     self_is_down,       MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
