// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Event Queue data for mouse wheel input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->wheel.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->wheel.which);
}

PRIVATE
mrb_value self_get_direction(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->wheel.direction);
}

PRIVATE
mrb_value self_get_x(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->wheel.x);
}

PRIVATE
mrb_value self_get_y(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->wheel.y);
}

PRIVATE
mrb_value self_get_x_relative(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->wheel.mouse_x);
}

PRIVATE
mrb_value self_get_y_relative(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->wheel.mouse_y);
}

PUBLIC
void DefineMouseWheelModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *mouse_wheel    = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    mouse_wheel    = mrb_define_module_under(mrb, external_event, "MouseWheel");

    mrb_define_const(mrb, mouse_wheel, "DIRECTION_NORMAL",  mrb_int_value(mrb, SDL_MOUSEWHEEL_NORMAL));
    mrb_define_const(mrb, mouse_wheel, "DIRECTION_FLIPPED", mrb_int_value(mrb, SDL_MOUSEWHEEL_FLIPPED));

    mrb_define_module_function(mrb, mouse_wheel, "timestamp",  self_get_timestamp,  MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_wheel, "which",      self_get_which,      MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_wheel, "direction",  self_get_direction,  MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_wheel, "x",          self_get_x,          MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_wheel, "y",          self_get_y,          MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_wheel, "x_relative", self_get_x_relative, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_wheel, "y_relative", self_get_y_relative, MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
