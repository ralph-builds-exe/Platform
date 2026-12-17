// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: 
#include "Internal.h"

PRIVATE SDL_Window *private_window     = NULL;
PRIVATE bool        private_hidden     = true;  // This must be hidden by default.
PRIVATE bool        private_fullscreen = false; // This must not be fullscreen ny default.

PRIVATE
mrb_value self_show(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_ShowWindow(private_window)) {
        RaiseRuntimeError(mrb);
    }

    private_hidden = false;

    return mrb_nil_value();
}

PRIVATE
mrb_value self_hide(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_HideWindow(private_window)) {
        RaiseRuntimeError(mrb);
    }

    private_hidden = true;

    return mrb_nil_value();
}

PRIVATE
mrb_value self_set_size(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int width  = 0;
    mrb_int height = 0;

    IGNORE_RETURN mrb_get_args(mrb, "ii", &width, &height);

    if(!SDL_SetWindowSize(private_window, width, height)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_get_width(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    int width = 0;

    if(!SDL_GetWindowSize(private_window, &width, NULL)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, width);
}

PRIVATE
mrb_value self_get_height(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    int height = 0;

    if(!SDL_GetWindowSize(private_window, NULL, &height)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, height);
}

PRIVATE
mrb_value self_set_title(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value title = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &title);

    if(!SDL_SetWindowTitle(private_window, mrb_str_to_cstr(mrb, title))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PUBLIC
bool GraphicsIcon(const char *value) {
    SDL_Surface *surface = NULL;

    surface = SDL_LoadBMP(value);
    if(!surface) {
        return false;
    }

    if(!SDL_SetWindowIcon(private_window, surface)) {
        return false;
    }

    SDL_DestroySurface(surface);

    return true;
}

PRIVATE
mrb_value self_set_icon(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    if(!GraphicsIcon(mrb_str_to_cstr(mrb, path))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_set_fullscreen(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_bool value = FALSE;

    mrb_get_args(mrb, "b", &value);

    if(!SDL_SetWindowFullscreen(private_window, value)) {
        RaiseRuntimeError(mrb);
    }

    private_fullscreen = value;

    return mrb_bool_value(value);
}

PRIVATE
mrb_value self_is_hidden(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(private_hidden);
}

PRIVATE
mrb_value self_is_fullscreen(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(private_fullscreen);
}

PUBLIC
void DefineWindowModule(mrb_state *mrb, SDL_Window *window) {
    struct RClass *module_window = NULL;

    private_window = window;

    SAVE_ARENA(mrb, arena_index);

    module_window = mrb_define_module(mrb, "Window");

    mrb_define_const(mrb, module_window, "DEFAULT_WIDTH",  mrb_int_value(mrb, DEFAULT_WINDOW_WIDTH));
    mrb_define_const(mrb, module_window, "DEFAULT_HEIGHT", mrb_int_value(mrb, DEFAULT_WINDOW_HEIGHT));

    mrb_define_module_function(mrb, module_window, "show",           self_show,           MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_window, "hide",           self_hide,           MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_window, "set_size",       self_set_size,       MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, module_window, "width",          self_get_width,      MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_window, "height",         self_get_height,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_window, "set_title",      self_set_title,      MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_window, "set_icon",       self_set_icon,       MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_window, "set_fullscreen", self_set_fullscreen, MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_window, "hidden?",        self_is_hidden,      MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_window, "fullscreen?",    self_is_fullscreen,  MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
