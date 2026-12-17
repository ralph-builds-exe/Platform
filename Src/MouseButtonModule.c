// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Event Queue for mouse button input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->button.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->button.which);
}

PRIVATE
mrb_value self_get_button(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->button.button);
}

PRIVATE
mrb_value self_is_down(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(private_event->button.down);
}

PRIVATE
mrb_value self_get_clicks(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->button.clicks);
}

PRIVATE
mrb_value self_get_x(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->button.x);
}

PRIVATE
mrb_value self_get_y(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_float_value(mrb, private_event->button.y);
}

PUBLIC
void DefineMouseButtonModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *mouse_button   = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    mouse_button   = mrb_define_module_under(mrb, external_event, "MouseButton");

    mrb_define_const(mrb, mouse_button, "LEFT",   mrb_int_value(mrb, SDL_BUTTON_LEFT));
    mrb_define_const(mrb, mouse_button, "MIDDLE", mrb_int_value(mrb, SDL_BUTTON_MIDDLE));
    mrb_define_const(mrb, mouse_button, "RIGHT",  mrb_int_value(mrb, SDL_BUTTON_RIGHT));
    mrb_define_const(mrb, mouse_button, "X1",     mrb_int_value(mrb, SDL_BUTTON_X1));
    mrb_define_const(mrb, mouse_button, "X2",     mrb_int_value(mrb, SDL_BUTTON_X2));

    mrb_define_module_function(mrb, mouse_button, "timestamp", self_get_timestamp, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_button, "which",     self_get_which,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_button, "button",    self_get_button,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_button, "down?",     self_is_down,       MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_button, "clicks",    self_get_clicks,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_button, "x",         self_get_x,         MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_button, "y",         self_get_y,         MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
