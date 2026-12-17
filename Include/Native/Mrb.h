// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Wrappers for common mruby procedures.
#ifndef MRB_H
#define MRB_H

#include "Error.h"

#define SAVE_ARENA(mrb, arena_index)    int arena_index = mrb_gc_arena_save(mrb)
#define RESTORE_ARENA(mrb, arena_index) mrb_gc_arena_restore(mrb, arena_index)

#define SET_INSTANCE_TYPE(klass) MRB_SET_INSTANCE_TT(klass, MRB_TT_CDATA)

PLATFORM_INLINE
mrb_value MrbObjNew(mrb_state       *mrb,
                    const char      *name,
                    mrb_int          argument_counter,
                    const mrb_value *argument_values) {

    return mrb_obj_new(mrb, mrb_class_get(mrb, name), argument_counter, argument_values);
}

PLATFORM_INLINE
mrb_value MrbObjDup(mrb_state *mrb, mrb_value original, const char *name) {
   return mrb_obj_dup(mrb, mrb_iv_get(mrb, original, mrb_intern_cstr(mrb, name)));
}

PLATFORM_INLINE
void SetInstanceVariable(mrb_state  *mrb,
                         mrb_value   self,
                         const char *name,
                         mrb_value   object) {

    mrb_iv_set(mrb, self, mrb_intern_cstr(mrb, name), object);
}

PLATFORM_INLINE
mrb_value GetInstanceVariable(mrb_state *mrb, mrb_value self, const char *name) {
    return mrb_iv_get(mrb, self, mrb_intern_cstr(mrb, name));
}

PLATFORM_INLINE
mrb_int GetInstanceVariableInt(mrb_state *mrb, mrb_value self, const char *name) {
    return mrb_int(mrb, GetInstanceVariable(mrb, self, name));
}

PLATFORM_INLINE
void TypeCheckMrbObject(mrb_state  *mrb,
                        mrb_value   value_argument,
                        const char *name_expected,
                        const char *name_object) {
    const char *format      = "A %s object was expected for %s";
    const char *name_actual = DATA_TYPE(value_argument)->struct_name;
    int         status      = 0;

    status = mrb_data_p(value_argument);
    if(!status) {
        IGNORE_RETURN SDL_SetError(format, name_expected, name_object);

        RaiseTypeError(mrb);
    }

    status = SDL_strcmp(name_expected, name_actual);
    if(status != 0) {
        IGNORE_RETURN SDL_SetError(format, name_expected, name_object);

        RaiseTypeError(mrb);
    }
}

#endif // MRB_H
