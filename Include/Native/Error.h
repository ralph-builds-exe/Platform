// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Error Handling Functions
#ifndef EXERROR_H
#define EXERROR_H

#include "Common.h"

#define PLATFORM_EXIT_SUCCESS 0
#define PLATFORM_EXIT_FAILURE 1

PLATFORM_INLINE
void RaiseError(mrb_state *mrb, struct RClass *c, const char *msg) {
    mrb_raisef(mrb, c, "%s: %s", msg, SDL_GetError());
}

PLATFORM_INLINE
void RaiseRuntimeError(mrb_state *mrb) {
    RaiseError(mrb, E_RUNTIME_ERROR, "Runtime Error");
}

PLATFORM_INLINE
void RaiseTypeError(mrb_state *mrb) {
    RaiseError(mrb, E_TYPE_ERROR, "Type Error");
}

PLATFORM_INLINE
void SetErrorMrbState(mrb_state *mrb) {
    mrb_sym    sym = 0;
    mrb_value  val = {0};
    char      *msg = NULL;

    SDL_assert(mrb->exc);

    val = mrb_obj_value(mrb->exc);
    sym = mrb_intern_lit(mrb, "to_s");
    val = mrb_funcall_argv(mrb, val, sym, 0, NULL);
    msg = mrb_str_to_cstr(mrb, val);

    IGNORE_RETURN SDL_SetError("%s", msg);
}

PLATFORM_INLINE
void SetErrorPhysfs(void) {
    int         code = 0;
    const char *msg  = 0;

    code = PHYSFS_getLastErrorCode();
    msg  = PHYSFS_getErrorByCode(code);

    IGNORE_RETURN SDL_SetError("%s", msg);
}

#endif /*EXERROR_H*/
