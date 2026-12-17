// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Represents System Processes

#include "Internal.h"
#include "Process.c"

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    SDL_Process  *process             = NULL;
    char        **internal_arguments  = NULL;
    mrb_value     external_arguments  = {0};
    mrb_bool      external_pipe       = FALSE;
    mrb_int       external_array_size = 0;
    mrb_value     keyword_values[1]   = {0};
    mrb_kwargs    keyword_arguments   = {0};
    mrb_sym       keyword_names[1]    = {0};

    keyword_names[0]  = mrb_intern_cstr(mrb, "io");
    keyword_values[0] = mrb_nil_value();

    keyword_arguments.num      = 1;
    keyword_arguments.required = 0;
    keyword_arguments.table    = keyword_names;
    keyword_arguments.values   = keyword_values;

    IGNORE_RETURN mrb_get_args(mrb, "A:", &external_arguments, &keyword_arguments);

    external_array_size = RARRAY_LEN(external_arguments);
    internal_arguments  = mrb_calloc(mrb, external_array_size + 1, sizeof(char *));

    for(int i = 0;i < external_array_size;++i) {
        internal_arguments[i] = mrb_str_to_cstr(mrb, mrb_ary_entry(external_arguments, i));
    }

    switch(mrb_type(keyword_values[0])) {
        case MRB_TT_TRUE:
            external_pipe = true;
            break;
        default:
            external_pipe = false;
            break;
    }

    process = SDL_CreateProcess((const char **)internal_arguments, external_pipe);
    if(!process) {
        RaiseRuntimeError(mrb);
    }

    mrb_free(mrb, internal_arguments);

    SetInstanceVariable(mrb, self, "@is_closed", mrb_nil_value());

    DATA_PTR(self) = process;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {

    IGNORE_RETURN SDL_SetError("Process cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}

PRIVATE
mrb_value close(mrb_state *mrb, mrb_value self) {

    SDL_DestroyProcess(DATA_PTR(self));

    DATA_PTR(self) = NULL;

    SetInstanceVariable(mrb, self, "@is_closed", mrb_true_value());

    return mrb_nil_value();
}

PRIVATE
mrb_value is_closed(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@is_closed");
}

PRIVATE
mrb_value stop(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_bool force = TRUE;

    IGNORE_RETURN mrb_get_args(mrb, "|b", &force);

    if(!SDL_KillProcess(DATA_PTR(self), force)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value read(mrb_state *mrb, mrb_value self) {
    size_t  data_size = 0;
    int     exit_code = 0;
    Buffer *out       = NULL;

    out = SDL_ReadProcess(DATA_PTR(self), &data_size, &exit_code);
    if(!out) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariable(mrb, self, "@exit_code", mrb_int_value(mrb, exit_code));

    return mrb_str_new(mrb, (const char *)out, (mrb_int)data_size);
}

PRIVATE
mrb_value exit_code(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@exit_code");
}

PRIVATE
mrb_value wait(mrb_state *mrb, mrb_value self) {
    mrb_bool block     = TRUE;
    int      exit_code = 0;

    IGNORE_RETURN mrb_get_args(mrb, "|b", &block);

    if(!SDL_WaitProcess(DATA_PTR(self), block, &exit_code)) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariable(mrb, self, "@exit_code", mrb_int_value(mrb, exit_code));

    return mrb_nil_value();
}

PUBLIC
void DefineProcessClass(mrb_state *mrb) {
    struct RClass *process = NULL;

    SAVE_ARENA(mrb, arena_index);

    process = mrb_define_class(mrb, "Process", mrb->object_class);

    mrb_define_method(mrb, process, "initialize",      initialize,      MRB_ARGS_REQ(1)|MRB_ARGS_KEY(1, 1));
    mrb_define_method(mrb, process, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, process, "close",           close,           MRB_ARGS_NONE());
    mrb_define_method(mrb, process, "closed?",         is_closed,       MRB_ARGS_NONE());
    mrb_define_method(mrb, process, "stop",            stop,            MRB_ARGS_OPT(1));
    mrb_define_method(mrb, process, "read",            read,            MRB_ARGS_NONE());
    mrb_define_method(mrb, process, "exit_code",       exit_code,       MRB_ARGS_NONE());
    mrb_define_method(mrb, process, "wait",            wait,            MRB_ARGS_OPT(1));

    IGNORE_RETURN mrb_load_irep(mrb, Process_symbol);

    RESTORE_ARENA(mrb, arena_index);
}
