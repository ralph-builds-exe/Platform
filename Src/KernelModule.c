// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: The Kernel Module Extension
#include "Internal.h"
#include "Kernel.c"

PRIVATE
mrb_value assert_true(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value label   = {0};
    mrb_value value_a = {0};
    mrb_value value_b = {0};
    mrb_value value_c = {0};
    mrb_bool  cond    = FALSE;

    IGNORE_RETURN mrb_get_args(mrb, "Soo", &label, &value_a, &value_b);

    value_c = mrb_funcall(mrb, value_a, "eql?", 1, value_b);
    cond    = mrb_bool(value_c);
    if(!cond) {
        IGNORE_RETURN SDL_SetError("%s", mrb_str_to_cstr(mrb, label));

        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value kernel_absolute_path(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_path  = {0};
    char      *internal_path  = NULL;
    char       path[PATH_MAX] = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &external_path);

    internal_path = mrb_str_to_cstr(mrb, external_path);

    if(!AbsolutePath(internal_path, path)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_str_new_cstr(mrb, path);
}

PRIVATE
mrb_value load_mrb(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value   external_path = {0};
    char       *internal_path = NULL;
    char       *script        = NULL;
    BufferSize  size          = 0;

    IGNORE_RETURN mrb_get_args(mrb, "S", &external_path);

    internal_path = mrb_str_to_cstr(mrb, external_path);

    script        = GetFileBuffer(internal_path, &size);
    if(!script) {
        RaiseRuntimeError(mrb);
    }

    if(HasExtname(internal_path, ".rb")) {
        IGNORE_RETURN mrb_load_string(mrb, script);
    }
    else {
        SAVE_ARENA(mrb, arena_index);

        IGNORE_RETURN mrb_load_irep_buf(mrb, script, size);

        RESTORE_ARENA(mrb, arena_index);
    }

    FreeBuffer(script);

    return mrb_nil_value();
}

PRIVATE
mrb_value load_native_basic(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    if(!NativeLoadBasic(mrb, mrb_str_to_cstr(mrb, path))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value open_url(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value url = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &url);

    if(!SDL_OpenURL(mrb_str_to_cstr(mrb, url))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value clear_error(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    IGNORE_RETURN SDL_ClearError();

    return mrb_nil_value();
}

PRIVATE
mrb_value GetArgumentValuesArray(mrb_state *mrb,
                                 int        argument_counter,
                                 char     **argument_values) {
    mrb_value array = {0};

    array = mrb_ary_new_capa(mrb, argument_counter);

    for(int i = 1;i < argument_counter;++i) {
        mrb_ary_push(mrb,
                     array,
                     mrb_str_new_cstr(mrb, argument_values[i]));
    }

    return array;
}

PUBLIC
void ExtendKernelModule(mrb_state *mrb,
                        int        argument_counter,
                        char      *argument_values[]) {

    struct RClass *kernel = mrb->kernel_module;

    SAVE_ARENA(mrb, arena_index);

    mrb_define_const(mrb, kernel, "EXECUTABLE_NAME",       mrb_str_new_cstr(mrb, *argument_values));
    mrb_define_const(mrb, kernel, "ARGV",                  GetArgumentValuesArray(mrb, argument_counter, argument_values));
    mrb_define_const(mrb, kernel, "MAJOR",                 mrb_str_new_cstr(mrb, PLATFORM_MAJOR_VERSION));
    mrb_define_const(mrb, kernel, "MINOR",                 mrb_str_new_cstr(mrb, PLATFORM_MINOR_VERSION));
    mrb_define_const(mrb, kernel, "PATCH",                 mrb_str_new_cstr(mrb, PLATFORM_PATCH_VERSION));
    mrb_define_const(mrb, kernel, "RELEASE_TYPE",          mrb_str_new_cstr(mrb, PLATFORM_RELEASE_TYPE));
    mrb_define_const(mrb, kernel, "COPYRIGHT",             mrb_str_new_cstr(mrb, PLATFORM_COPYRIGHT));
    mrb_define_const(mrb, kernel, "PLATFORM",              mrb_str_new_cstr(mrb, PLATFORM_PLATFORM));
    mrb_define_const(mrb, kernel, "NATIVE_LOAD_COUNT_MAX", mrb_int_value   (mrb, NATIVE_LOAD_COUNT_MAX));

    mrb_define_method(mrb, kernel, "assert_true",       assert_true,          MRB_ARGS_REQ(3));
    mrb_define_method(mrb, kernel, "absolute_path",     kernel_absolute_path, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, kernel, "load_mrb",          load_mrb,             MRB_ARGS_REQ(1));
    mrb_define_method(mrb, kernel, "load_native_basic", load_native_basic,    MRB_ARGS_REQ(1));
    mrb_define_method(mrb, kernel, "open_url",          open_url,             MRB_ARGS_REQ(1));
    mrb_define_method(mrb, kernel, "clear_error",       clear_error,          MRB_ARGS_NONE());

    IGNORE_RETURN mrb_load_irep(mrb, Kernel_symbol);

    RESTORE_ARENA(mrb, arena_index);
}
