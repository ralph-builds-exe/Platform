// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Event Queue data for mouse device input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->mdevice.timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->mdevice.which);
}

PUBLIC
void DefineMouseDeviceModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *mouse_device   = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    mouse_device   = mrb_define_module_under(mrb, external_event, "MouseDevice");

    mrb_define_module_function(mrb, mouse_device, "timestamp", self_get_timestamp, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, mouse_device, "which",     self_get_which,     MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
