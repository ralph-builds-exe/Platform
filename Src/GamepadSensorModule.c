// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Event Queue for gamepad sensor input.
#include "Internal.h"

PRIVATE SDL_Event *private_event = NULL;

PRIVATE
mrb_value self_get_timestamp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gsensor.timestamp);
}

PRIVATE
mrb_value self_get_timestamp_sensor(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gsensor.sensor_timestamp);
}

PRIVATE
mrb_value self_get_which(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gsensor.which);
}

PRIVATE
mrb_value self_get_sensor(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_int_value(mrb, private_event->gsensor.sensor);
}

PRIVATE
mrb_value self_get_data(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value ary = {0};

    ary = mrb_ary_new_capa(mrb, 3);

    for(int i = 0;i < 3;++i) {
        mrb_ary_set(mrb, ary, i, mrb_float_value(mrb, private_event->gsensor.data[i]));
    }

    return ary;
}

PUBLIC
void DefineGamepadSensorModule(mrb_state *mrb, SDL_Event *event) {
    struct RClass *gamepad_sensor = NULL;
    struct RClass *external_event = NULL;

    private_event = event;

    SAVE_ARENA(mrb, arena_index);

    external_event = mrb_module_get(mrb, "Event");
    gamepad_sensor = mrb_define_module_under(mrb, external_event, "GamepadSensor");

    mrb_define_module_function(mrb, gamepad_sensor, "timestamp",        self_get_timestamp,        MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_sensor, "timestamp_sensor", self_get_timestamp_sensor, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_sensor, "which",            self_get_which,            MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_sensor, "sensor",           self_get_sensor,           MRB_ARGS_NONE());
    mrb_define_module_function(mrb, gamepad_sensor, "data",             self_get_data,             MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
