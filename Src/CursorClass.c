// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Represents The Mouse Cursor
#include "Internal.h"

PRIVATE SDL_Window *private_window = NULL;

// Cursor Functions

PRIVATE
void DestroyCursor(SDL_Cursor *cursor) {
    if(!cursor) {
        return;
    }

    SDL_DestroyCursor(cursor);
}

PRIVATE
SDL_Cursor *CreateSystemCursor(SDL_SystemCursor id) {
    return SDL_CreateSystemCursor(id);
}

PRIVATE
SDL_Cursor *CreateCustomCursor(const char *path,
                               int         hot_x,
                               int         hot_y,
                               SDL_Color  *key) {
    SDL_Cursor  *cursor  = NULL;
    SDL_Surface *surface = NULL;

    surface = CreateSurfaceForImage(path, key);
    if(!surface) {
        return NULL;
    }

    cursor = SDL_CreateColorCursor(surface, hot_x, hot_y);
    if(!cursor) {
        SDL_DestroySurface(surface);
        return NULL;
    }

    SDL_DestroySurface(surface);

    return cursor;
}

PRIVATE SDL_INLINE
bool IsCursorHidden(void) {
    return !SDL_CursorVisible();
}

// Graphics Subsystem

PRIVATE
void cursor_dispose(mrb_state *mrb, Buffer *cursor) {
    UNUSED_ARGUMENT mrb;

    DestroyCursor(cursor);
}

PRIVATE struct mrb_data_type cursor_data = { "Cursor", cursor_dispose };

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    SDL_Cursor *cursor            = NULL;
    mrb_value   cursor_type       = mrb_int_value(mrb, SDL_SYSTEM_CURSOR_DEFAULT);
    mrb_int     hot_x             = 0;
    mrb_int     hot_y             = 0;
    mrb_value   keyword_values[1] = {0};
    mrb_kwargs  keyword_arguments = {0};
    mrb_sym     keyword_names[1]  = {0};

    keyword_names[0]  = mrb_intern_cstr(mrb, "color_key");
    keyword_values[0] = mrb_nil_value();

    keyword_arguments.num      = 1;
    keyword_arguments.required = 0;
    keyword_arguments.table    = keyword_names;
    keyword_arguments.values   = keyword_values;

    IGNORE_RETURN mrb_get_args(mrb, "|oii:", &cursor_type, &hot_x, &hot_y, &keyword_arguments);

    switch(mrb_type(cursor_type)) {
        case MRB_TT_INTEGER:
            cursor = CreateSystemCursor(mrb_int(mrb, cursor_type));
            break;
        case MRB_TT_STRING:
            cursor = CreateCustomCursor(mrb_str_to_cstr(mrb, cursor_type),
                                        hot_x,
                                        hot_y,
                                        ColorKeyFromKeywordArgument(keyword_values));
            break;
        default:
            cursor = NULL; // Just for good measure.
            
            IGNORE_RETURN SDL_SetError("Cursor argument must either be a path(String) or id(Integer)");
            break;
    }

    if(!cursor) {
        RaiseRuntimeError(mrb);
    }

    if(!SDL_SetCursor(cursor)) {
        RaiseRuntimeError(mrb);
    }

    if(!SDL_ShowCursor()) {
        RaiseRuntimeError(mrb);
    }

    DATA_PTR(self)  = cursor;
    DATA_TYPE(self) = &cursor_data;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT copy;

    IGNORE_RETURN SDL_SetError("Cursor cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}

PRIVATE
mrb_value show(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_ShowCursor()) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value hide(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_HideCursor()) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PUBLIC
mrb_value is_hidden(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(IsCursorHidden());
}

PUBLIC
void DefineCursorClass(mrb_state *mrb, SDL_Window *window) {
    struct RClass *cursor = NULL;

    private_window = window;

    SAVE_ARENA(mrb, arena_index);

    cursor = mrb_define_class(mrb, "Cursor", mrb->object_class);
    SET_INSTANCE_TYPE(cursor);

    mrb_define_const(mrb, cursor, "DEFAULT",       mrb_int_value(mrb, SDL_SYSTEM_CURSOR_DEFAULT));
    mrb_define_const(mrb, cursor, "TEXT",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_TEXT));
    mrb_define_const(mrb, cursor, "WAIT",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_WAIT));
    mrb_define_const(mrb, cursor, "CROSSHAIR",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_CROSSHAIR));
    mrb_define_const(mrb, cursor, "PROGRESS",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_PROGRESS));
    mrb_define_const(mrb, cursor, "NWSE_RESIZE",   mrb_int_value(mrb, SDL_SYSTEM_CURSOR_NWSE_RESIZE));
    mrb_define_const(mrb, cursor, "EW_RESIZE",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_EW_RESIZE));
    mrb_define_const(mrb, cursor, "NS_RESIZE",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_NS_RESIZE));
    mrb_define_const(mrb, cursor, "MOVE",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_MOVE));
    mrb_define_const(mrb, cursor, "NOT_ALLOWED",   mrb_int_value(mrb, SDL_SYSTEM_CURSOR_NOT_ALLOWED));
    mrb_define_const(mrb, cursor, "POINTER",       mrb_int_value(mrb, SDL_SYSTEM_CURSOR_POINTER));
    mrb_define_const(mrb, cursor, "NW_RESIZE",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_NW_RESIZE));
    mrb_define_const(mrb, cursor, "N_RESIZE",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_N_RESIZE));
    mrb_define_const(mrb, cursor, "NE_RESIZE",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_NE_RESIZE));
    mrb_define_const(mrb, cursor, "E_RESIZE",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_E_RESIZE));
    mrb_define_const(mrb, cursor, "SE_RESIZE",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_SE_RESIZE));
    mrb_define_const(mrb, cursor, "S_RESIZE",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_S_RESIZE));
    mrb_define_const(mrb, cursor, "SW_RESIZE",     mrb_int_value(mrb, SDL_SYSTEM_CURSOR_SW_RESIZE));
    mrb_define_const(mrb, cursor, "W_RESIZE",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_W_RESIZE));
    // FIXME: These are in the online docs, but not in the latest release version. 
    // Come back to this later...
    //mrb_define_const(mrb, cursor, "CONTEXT_MENU",  mrb_int_value(mrb, SDL_SYSTEM_CURSOR_CONTEXT_MENU));
    //mrb_define_const(mrb, cursor, "HELP",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_HELP));
    //mrb_define_const(mrb, cursor, "CELL",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_CELL));
    //mrb_define_const(mrb, cursor, "VERTICAL_TEXT", mrb_int_value(mrb, SDL_SYSTEM_CURSOR_VERTICAL_TEXT));
    //mrb_define_const(mrb, cursor, "ALIAS",         mrb_int_value(mrb, SDL_SYSTEM_CURSOR_ALIAS));
    //mrb_define_const(mrb, cursor, "COPY",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_COPY));
    //mrb_define_const(mrb, cursor, "NO_DROP",       mrb_int_value(mrb, SDL_SYSTEM_CURSOR_NO_DROP));
    //mrb_define_const(mrb, cursor, "GRAB",          mrb_int_value(mrb, SDL_SYSTEM_CURSOR_GRAB));
    //mrb_define_const(mrb, cursor, "GRABBING",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_GRABBING));
    //mrb_define_const(mrb, cursor, "COL_RESIZE",    mrb_int_value(mrb, SDL_SYSTEM_CURSOR_COL_RESIZE));
    //mrb_define_const(mrb, cursor, "ROW_RESIZE",    mrb_int_value(mrb, SDL_SYSTEM_CURSOR_ROW_RESIZE));
    //mrb_define_const(mrb, cursor, "ALL_SCROLL",    mrb_int_value(mrb, SDL_SYSTEM_CURSOR_ALL_SCROLL));
    //mrb_define_const(mrb, cursor, "ZOOM_IN",       mrb_int_value(mrb, SDL_SYSTEM_CURSOR_ZOOM_IN));
    //mrb_define_const(mrb, cursor, "ZOOM_OUT",      mrb_int_value(mrb, SDL_SYSTEM_CURSOR_ZOOM_OUT));

    mrb_define_method(mrb, cursor, "initialize",      initialize,      MRB_ARGS_OPT(3)|MRB_ARGS_KEY(1, 1));
    mrb_define_method(mrb, cursor, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, cursor, "show",            show,            MRB_ARGS_NONE());
    mrb_define_method(mrb, cursor, "hide",            hide,            MRB_ARGS_NONE());
    mrb_define_method(mrb, cursor, "hidden?",         is_hidden,       MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
