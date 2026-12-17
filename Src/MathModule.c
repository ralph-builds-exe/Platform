// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Math Module
#include "Internal.h"

#define PI 3.14159265358979323846264338327950288
#define E  2.718281828459045

PRIVATE
mrb_value self_acos(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_acos(value));
}

PRIVATE
mrb_value self_asin(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_asin(value));
}

PRIVATE
mrb_value self_atan(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_atan(value));
}

PRIVATE
mrb_value self_atan2(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value_1 = 0.0;
    mrb_float value_2 = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "ff", &value_1, &value_2);

    return mrb_float_value(mrb, SDL_atan2(value_1, value_2));
}

PRIVATE
mrb_value self_ceil(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_ceil(value));
}

PRIVATE
mrb_value self_cos(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_cos(value));
}

PRIVATE
mrb_value self_exp(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_exp(value));
}

PRIVATE
mrb_value self_fabs(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_fabs(value));
}

PRIVATE
mrb_value self_floor(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_floor(value));
}

PRIVATE
mrb_value self_trunc(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_trunc(value));
}

PRIVATE
mrb_value self_fmod(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float x = 0;
    mrb_float y = 0;

    IGNORE_RETURN mrb_get_args(mrb, "ff", &x, &y);

    return mrb_float_value(mrb, SDL_fmod(x, y));
}

PRIVATE
mrb_value self_log(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_log(value));
}

PRIVATE
mrb_value self_log10(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_log10(value));
}

PRIVATE
mrb_value self_pow(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float x = 0;
    mrb_float y = 0;

    IGNORE_RETURN mrb_get_args(mrb, "ff", &x, &y);

    return mrb_float_value(mrb, SDL_pow(x, y));
}

PRIVATE
mrb_value self_round(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_round(value));
}

PRIVATE
mrb_value self_lround(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_int_value(mrb, SDL_lround(value));
}

PRIVATE
mrb_value self_sin(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_sin(value));
}

PRIVATE
mrb_value self_sqrt(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_sqrt(value));
}

PRIVATE
mrb_value self_tan(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_float value = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &value);

    return mrb_float_value(mrb, SDL_tan(value));
}

PRIVATE
mrb_value self_abs(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    return mrb_int_value(mrb, SDL_abs(value));
}

PUBLIC
void DefineMathModule(mrb_state *mrb) {
    struct RClass *math = NULL;

    SAVE_ARENA(mrb, arena_index);

    math = mrb_define_module(mrb, "Math");

    mrb_define_const(mrb, math, "PI",      mrb_float_value(mrb, PI));
    mrb_define_const(mrb, math, "E",       mrb_float_value(mrb, E));
    mrb_define_const(mrb, math, "INT_MAX", mrb_int_value(mrb, MRB_INT_MAX));
    mrb_define_const(mrb, math, "INT_MIN", mrb_int_value(mrb, MRB_INT_MIN));

    mrb_define_module_function(mrb, math, "acos",   self_acos,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "asin",   self_asin,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "atan",   self_atan,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "atan2",  self_atan2,  MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, math, "ceil",   self_ceil,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "cos",    self_cos,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "exp",    self_exp,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "fabs",   self_fabs,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "floor",  self_floor,  MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "trunc",  self_trunc,  MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "fmod",   self_fmod,   MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, math, "log",    self_log,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "log10",  self_log10,  MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "pow",    self_pow,    MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, math, "round",  self_round,  MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "lround", self_lround, MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "sin",    self_sin,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "sqrt",   self_sqrt,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "tan",    self_tan,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, math, "abs",    self_abs,    MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
