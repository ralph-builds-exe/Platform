// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Time Retrieval Methods
#include "Internal.h"

PRIVATE mrb_sym private_sym_year        = 0;
PRIVATE mrb_sym private_sym_month       = 0;
PRIVATE mrb_sym private_sym_day         = 0;
PRIVATE mrb_sym private_sym_hour        = 0;
PRIVATE mrb_sym private_sym_minute      = 0;
PRIVATE mrb_sym private_sym_second      = 0;
PRIVATE mrb_sym private_sym_nanosecond  = 0;
PRIVATE mrb_sym private_sym_day_of_week = 0;
PRIVATE mrb_sym private_sym_utc_offset  = 0;

PRIVATE SDL_INLINE
void InitDateTimeSymbols(mrb_state *mrb) {
    private_sym_year        = mrb_intern_lit(mrb, "year");
    private_sym_month       = mrb_intern_lit(mrb, "month");
    private_sym_day         = mrb_intern_lit(mrb, "day");
    private_sym_hour        = mrb_intern_lit(mrb, "hour");
    private_sym_minute      = mrb_intern_lit(mrb, "minute");
    private_sym_second      = mrb_intern_lit(mrb, "second");
    private_sym_nanosecond  = mrb_intern_lit(mrb, "nanosecond");
    private_sym_day_of_week = mrb_intern_lit(mrb, "day_of_week");
    private_sym_utc_offset  = mrb_intern_lit(mrb, "utc_offset");
}

PRIVATE
bool GetDateTime(SDL_DateTime *date_time, SDL_Time time, bool use_local) {
    SDL_Time ticks   = 0;
    bool     no_time = (time < 0);

    if(no_time) {
        if(!SDL_GetCurrentTime(&ticks)) {
            return false;
        }
    }
    else {
        ticks = time;
    }

    if(!SDL_TimeToDateTime(ticks, date_time, use_local)) {
        return false;
    }

    return true;
}

PRIVATE
mrb_value self_now(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_DateTime date_time = {0};
    mrb_int      time      = -1;
    mrb_bool     use_local = true;
    mrb_value    hash      = {0};

    IGNORE_RETURN mrb_get_args(mrb, "|ib", &time, &use_local);

    if(!GetDateTime(&date_time, time, use_local)) {
        RaiseRuntimeError(mrb);
    }

    hash = mrb_hash_new_capa(mrb, 9);

    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_year),        mrb_int_value(mrb, date_time.year));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_month),       mrb_int_value(mrb, date_time.month));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_day),         mrb_int_value(mrb, date_time.day));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_hour),        mrb_int_value(mrb, date_time.hour));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_minute),      mrb_int_value(mrb, date_time.minute));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_second),      mrb_int_value(mrb, date_time.second));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_nanosecond),  mrb_int_value(mrb, date_time.nanosecond));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_day_of_week), mrb_int_value(mrb, date_time.day_of_week));
    mrb_hash_set(mrb, hash, mrb_symbol_value(private_sym_utc_offset),  mrb_int_value(mrb, date_time.utc_offset));

    return hash;
}

PRIVATE
mrb_value self_format_date(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_DateFormat format = 0;

    if(!SDL_GetDateTimeLocalePreferences(&format, NULL)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, format);
}

PRIVATE
mrb_value self_format(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_TimeFormat format = 0;

    if(!SDL_GetDateTimeLocalePreferences(NULL, &format)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, format);
}

PRIVATE
mrb_value self_to_seconds(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int ns = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &ns);

    return mrb_int_value(mrb, SDL_NS_TO_SECONDS(ns));
}

PRIVATE
mrb_value self_to_nanoseconds(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int s = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &s);

    return mrb_int_value(mrb, SDL_SECONDS_TO_NS(s));
}

PUBLIC
void DefineTimeModule(mrb_state *mrb) {
    struct RClass *time = NULL;

    InitDateTimeSymbols(mrb);

    SAVE_ARENA(mrb, arena_index);

    time = mrb_define_module(mrb, "Time");

    mrb_define_const(mrb, time, "MAX",                  mrb_int_value(mrb, SDL_MAX_TIME));
    mrb_define_const(mrb, time, "MIN",                  mrb_int_value(mrb, SDL_MIN_TIME));
    mrb_define_const(mrb, time, "DATE_FORMAT_YYYYMMDD", mrb_int_value(mrb, SDL_DATE_FORMAT_YYYYMMDD));
    mrb_define_const(mrb, time, "DATE_FORMAT_DDMMYYYY", mrb_int_value(mrb, SDL_DATE_FORMAT_DDMMYYYY));
    mrb_define_const(mrb, time, "DATE_FORMAT_MMDDYYYY", mrb_int_value(mrb, SDL_DATE_FORMAT_MMDDYYYY));
    mrb_define_const(mrb, time, "FORMAT_24HR",          mrb_int_value(mrb, SDL_TIME_FORMAT_24HR));
    mrb_define_const(mrb, time, "FORMAT_12HR",          mrb_int_value(mrb, SDL_TIME_FORMAT_12HR));

    mrb_define_module_function(mrb, time, "now",            self_now,            MRB_ARGS_OPT(2));
    mrb_define_module_function(mrb, time, "format_date",    self_format_date,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, time, "format",         self_format,         MRB_ARGS_NONE());
    mrb_define_module_function(mrb, time, "to_seconds",     self_to_seconds,     MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, time, "to_nanoseconds", self_to_nanoseconds, MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
