// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Event Queue data for mouse motion input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.which);
}

PRIVATE
mrb_value self_get_button(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.state);
}

PRIVATE
mrb_value self_get_x(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.x);
}

PRIVATE
mrb_value self_get_y(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.y);
}

PRIVATE
mrb_value self_get_x_relative(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.xrel);
}

PRIVATE
mrb_value self_get_y_relative(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->motion.yrel);
}

PUBLIC
void DefineMouseMotionModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *mouse_motion   = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    mouse_motion   = mrb_define_module_under(mrb, external_event, "MouseMotion");

    mrb_define_module_function(mrb, mouse_motion, "timestamp",  self_get_timestamp,  MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_motion, "which",      self_get_which,      MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_motion, "button",     self_get_button,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_motion, "x",          self_get_x,          MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_motion, "y",          self_get_y,          MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_motion, "x_relative", self_get_x_relative, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_motion, "y_relative", self_get_y_relative, MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
