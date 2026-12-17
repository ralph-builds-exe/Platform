// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: This module is useful for debugging but also just for outputting information quickly.
#include "Internal.h"

PRIVATE
char *GetLogMessage(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int    argument_counter = 0;
    mrb_value *argument_value   = NULL;
    mrb_value  array            = {0};

    IGNORE_RETURN mrb_get_args(mrb, "*", &argument_value, &argument_counter);

    array = mrb_ary_new_capa(mrb, argument_counter);

    for(int i = 0;i < argument_counter;++i) {
        mrb_ary_push(mrb, array, mrb_obj_as_string(mrb, argument_value[i]));
    }

    return RSTRING_PTR(mrb_ary_join(mrb, array, mrb_str_new_lit(mrb, " ")));
}

PRIVATE
mrb_value self_info(mrb_state *mrb, mrb_value self) {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "%s", GetLogMessage(mrb, self));

    return mrb_nil_value();
}

PRIVATE
mrb_value self_warn(mrb_state *mrb, mrb_value self) {
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", GetLogMessage(mrb, self));

    return mrb_nil_value();
}

PRIVATE
mrb_value self_error(mrb_state *mrb, mrb_value self) {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", GetLogMessage(mrb, self));

    return mrb_nil_value();
}

PUBLIC
void DefineLogModule(mrb_state *mrb) {
    struct RClass *log = NULL;

    SAVE_ARENA(mrb, arena_index);

    log = mrb_define_module(mrb, "Log");

    mrb_define_module_function(mrb, log, "info",  self_info,  MRB_ARGS_REST());
    mrb_define_module_function(mrb, log, "warn",  self_warn,  MRB_ARGS_REST());
    mrb_define_module_function(mrb, log, "error", self_error, MRB_ARGS_REST());

    RESTORE_ARENA(mrb, arena_index);
}
