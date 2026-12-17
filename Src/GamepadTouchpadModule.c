// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Event Queue for gamepad touchpad input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gtouchpad.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gtouchpad.which);
}

PRIVATE
mrb_value self_get_finger(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gtouchpad.finger);
}

PRIVATE
mrb_value self_get_touch_x(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->gtouchpad.x);
}

PRIVATE
mrb_value self_get_touch_y(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->gtouchpad.y);
}

PRIVATE
mrb_value self_get_pressure(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->gtouchpad.pressure);
}

PUBLIC
void DefineGamepadTouchpadModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *gamepad_touch  = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    gamepad_touch  = mrb_define_module_under(mrb, external_event, "GamepadTouchpad");

    mrb_define_module_function(mrb, gamepad_touch, "timestamp", self_get_timestamp, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_touch, "which",     self_get_which,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_touch, "finger",    self_get_finger,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_touch, "x",         self_get_touch_x,   MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_touch, "y",         self_get_touch_y,   MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_touch, "pressure",  self_get_pressure,  MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
