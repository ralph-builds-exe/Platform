// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Use this to get or set a specified environment variable.

#include "Internal.h"

PRIVATE SDL_Environment *private_environment = NULL;

PRIVATE
mrb_value self_get(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value   external_name   = {0};
    mrb_value   external_result = {0};
    char       *internal_name   = NULL;
    const char *internal_result = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "S", &external_name);

    internal_name   = mrb_str_to_cstr(mrb, external_name);
    internal_result = SDL_GetEnvironmentVariable(private_environment, internal_name);
    if(!internal_result) {
        return mrb_nil_value();
    }

    external_result = mrb_str_new_cstr(mrb, internal_result);

    return external_result;
}

PRIVATE
mrb_value self_set(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value value         = {0};
    mrb_value external_name = {0};
    char     *internal_name = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "SS", &external_name, &value);

    internal_name = mrb_str_to_cstr(mrb, external_name);

    if(!SDL_SetEnvironmentVariable(private_environment,
                                   internal_name,
                                   mrb_str_to_cstr(mrb, value),
                                   true)) {
        IGNORE_RETURN SDL_SetError("Failed to set evironment variable %s", internal_name);

        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());

        IGNORE_RETURN SDL_ClearError();

        return mrb_nil_value();
    }

    return value;
}

PUBLIC
void DefineEnvironmentModule(mrb_state *mrb, SDL_Environment *environment) {
    struct RClass *external_environment = NULL;

    private_environment = environment;

    SAVE_ARENA(mrb, arena_index);

    external_environment = mrb_define_module(mrb, "ENV");

    mrb_define_module_function(mrb, external_environment, "[]",  self_get, MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, external_environment, "[]=", self_set, MRB_ARGS_REQ(2));

    RESTORE_ARENA(mrb, arena_index);
}
