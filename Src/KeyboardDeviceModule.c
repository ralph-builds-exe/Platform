// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Event Queue for keyboard device input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->kdevice.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->kdevice.which);
}

PUBLIC
void DefineKeyboardDeviceModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *keyboard_device = NULL;
    struct RClass *external_event  = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event  = mrb_module_get(mrb, "Event");
    keyboard_device = mrb_define_module_under(mrb, external_event, "KeyboardDevice");

    mrb_define_module_function(mrb, keyboard_device, "timestamp", self_get_timestamp, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, keyboard_device, "which",     self_get_which,     MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
