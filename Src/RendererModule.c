// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: The Graphics Context
#include "Internal.h"

PRIVATE SDL_Renderer *private_renderer = NULL;
PRIVATE SDL_Color     private_color    = {0, 0, 0, 0};
PRIVATE SDL_BlendMode private_blend    = SDL_BLENDMODE_BLEND;
PRIVATE bool          private_is_vsync = true; // Vsync must be turned on by default.

PRIVATE
mrb_value self_refresh(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_SetRenderDrawBlendMode(private_renderer, private_blend)) {
        RaiseRuntimeError(mrb);
    }

    if(!SDL_SetRenderDrawColor(private_renderer,
                               private_color.r,
                               private_color.g,
                               private_color.b,
                               private_color.a)) {
        RaiseRuntimeError(mrb);
    }

    if(!SDL_RenderClear(private_renderer)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_draw(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    if(!SDL_RenderPresent(private_renderer)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_fill_rect(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_color = {0};
    mrb_value  rect           = {0};
    SDL_Color *internal_color = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "oo", &rect, &external_color);

    TypeCheckMrbObject(mrb, rect,           "Rect",  "Renderer.fill_rect");
    TypeCheckMrbObject(mrb, external_color, "Color", "Renderer.fill_rect");

    internal_color = DATA_PTR(external_color);

    if(!SDL_SetRenderDrawColor(private_renderer,
                               internal_color->r,
                               internal_color->g,
                               internal_color->b,
                               internal_color->a)) {

        RaiseRuntimeError(mrb);
    }

    if(!SDL_RenderFillRect(private_renderer, DATA_PTR(rect))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_fill_point(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value   external_color = {0};
    mrb_value   external_point = {0};
    SDL_Color  *internal_color = NULL;
    SDL_FPoint *internal_point = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "oo", &external_point, &external_color);

    TypeCheckMrbObject(mrb, external_point, "Point", "Renderer.fill_point");
    TypeCheckMrbObject(mrb, external_color, "Color", "Renderer.fill_point");

    internal_color = DATA_PTR(external_color);
    internal_point = DATA_PTR(external_point);

    if(!SDL_SetRenderDrawColor(private_renderer,
                               internal_color->r,
                               internal_color->g,
                               internal_color->b,
                               internal_color->a)) {
        RaiseRuntimeError(mrb);
    }

    if(!SDL_RenderPoint(private_renderer, internal_point->x, internal_point->y)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_fill_line(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value   external_color   = {0};
    mrb_value   external_point_1 = {0};
    mrb_value   external_point_2 = {0};
    SDL_Color  *internal_color   = NULL;
    SDL_FPoint *internal_point_1 = NULL;
    SDL_FPoint *internal_point_2 = NULL;

    IGNORE_RETURN mrb_get_args(mrb,
                               "ooo",
                               &external_point_1,
                               &external_point_2,
                               &external_color);

    TypeCheckMrbObject(mrb, external_point_1, "Point", "Renderer.fill_line");
    TypeCheckMrbObject(mrb, external_point_2, "Point", "Renderer.fill_line");
    TypeCheckMrbObject(mrb, external_color,   "Color", "Renderer.fill_line");

    internal_color   = DATA_PTR(external_color);
    internal_point_1 = DATA_PTR(external_point_1);
    internal_point_2 = DATA_PTR(external_point_2);

    if(!SDL_SetRenderDrawColor(private_renderer,
                               internal_color->r,
                               internal_color->g,
                               internal_color->b,
                               internal_color->a)) {

        RaiseRuntimeError(mrb);
    }

    if(!SDL_RenderLine(private_renderer,
                       internal_point_1->x,
                       internal_point_1->y,
                       internal_point_2->x,
                       internal_point_2->y)) {

        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_set_blend(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int blend = 0;

    mrb_get_args(mrb, "i", &blend);

    private_blend = blend;

    return mrb_int_value(mrb, blend);
}

PRIVATE
mrb_value self_set_color(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_color = {0};
    SDL_Color *internal_color = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "o", &external_color);

    TypeCheckMrbObject(mrb, external_color, "Color", "Renderer.color");

    internal_color = DATA_PTR(external_color);

    private_color.r = internal_color->r;
    private_color.g = internal_color->g;
    private_color.b = internal_color->b;
    private_color.a = internal_color->a;

    return external_color;
}

PRIVATE
mrb_value self_set_vsync(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_bool value = FALSE;

    IGNORE_RETURN mrb_get_args(mrb, "b", &value);

    if(!SDL_SetRenderVSync(private_renderer, value)) {
        RaiseRuntimeError(mrb);
    }

    private_is_vsync = value;

    return mrb_bool_value(value);
}

mrb_value self_is_vsync(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(private_is_vsync);
}

PRIVATE
mrb_value self_get_name(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    const char *name = SDL_GetRendererName(private_renderer);
    if(!name) {
        RaiseRuntimeError(mrb);
    }

    return mrb_str_new_cstr(mrb, name);
}

PRIVATE SDL_INLINE
Sint64 GraphicsMaxSize(void) {
    SDL_PropertiesID prop = 0;

    prop = SDL_GetRendererProperties(private_renderer);
    if(prop == 0) {
        return 0;
    }

    return SDL_GetNumberProperty(prop, SDL_PROP_RENDERER_MAX_TEXTURE_SIZE_NUMBER, 0);
}

PRIVATE
mrb_value self_get_max_size(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int value = 0;

    value = GraphicsMaxSize();
    if(!value) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value self_set_viewport(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_dest = {0};
    SDL_FRect *internal_dest = NULL;
    SDL_Rect   viewport      = {0};

    IGNORE_RETURN mrb_get_args(mrb, "o", &external_dest);

    TypeCheckMrbObject(mrb, external_dest, "Rect", "Renderer.viewport");

    internal_dest = DATA_PTR(external_dest);

    viewport.x = internal_dest->x;
    viewport.y = internal_dest->y;
    viewport.w = internal_dest->w;
    viewport.h = internal_dest->h;

    if(!SDL_SetRenderViewport(private_renderer, &viewport)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
bool InternalSave(SDL_Surface *surface, const char *path) {

    if(HasExtname(path, ".bmp")) {
        if(!SDL_SaveBMP(surface, path)) {
                return false;
        }
    }

    if(HasExtname(path, ".png")) {
        if(!SDL_SavePNG(surface, path)) {
            return false;
        }
    }

    return true;
}

PUBLIC
bool GraphicsSave(const char *path, SDL_FRect *f_dest) {
    SDL_Rect     dest    = {0};
    SDL_Surface *surface = NULL;

    if(f_dest) {
        dest.x = f_dest->x;
        dest.y = f_dest->y;
        dest.w = f_dest->w;
        dest.h = f_dest->h;

        surface = CreateSurfaceFromRenderer(&dest);
    }
    else {
        surface = CreateSurfaceFromRenderer(NULL);
    }

    if(!surface) {
        return false;
    }

    if(!InternalSave(surface, path)) {
        return false;
    }

    SDL_DestroySurface(surface);

    return true;
}

PRIVATE
mrb_value self_save(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  path          = {0};
    mrb_value  external_dest = {0};
    SDL_FRect *internal_dest = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "S|o", &path, &external_dest);

    if(!mrb_nil_p(external_dest)) {
        TypeCheckMrbObject(mrb, external_dest, "Rect", "Renderer.save");

        internal_dest = DATA_PTR(external_dest);
    }
    else {
        internal_dest = NULL;
    }

    if(!GraphicsSave(mrb_str_to_cstr(mrb, path), internal_dest)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PUBLIC
bool GraphicsGetPixel(SDL_FPoint *point, SDL_Color *color) {
    SDL_Surface *surface = NULL;

    surface = CreateSurfaceFromRenderer(NULL);
    if(!surface) {
        return false;
    }

    if(!SDL_ReadSurfacePixel(surface,
                             (int)point->x,
                             (int)point->y,
                             &color->r,
                             &color->g,
                             &color->b,
                             &color->a)) {
        SDL_DestroySurface(surface);
        return false;
    }

    SDL_DestroySurface(surface);

    return true;
}

PRIVATE
mrb_value self_get_pixel(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    struct RClass *klass              = NULL;
    mrb_value      argument_values[4] = {0};
    mrb_value      point              = {0};
    mrb_value      external_color     = {0};
    SDL_Color      internal_color     = {0};

    IGNORE_RETURN mrb_get_args(mrb, "o", &point);

    if(!GraphicsGetPixel(DATA_PTR(point), &internal_color)) {
        RaiseRuntimeError(mrb);
    }

    klass              = mrb_class_get(mrb, "Color");
    argument_values[0] = mrb_int_value(mrb, internal_color.r);
    argument_values[1] = mrb_int_value(mrb, internal_color.g);
    argument_values[2] = mrb_int_value(mrb, internal_color.b);
    argument_values[3] = mrb_int_value(mrb, internal_color.a);
    external_color     = mrb_obj_new(mrb, klass, 4, argument_values);

    return external_color;
}

PRIVATE
mrb_value self_take_screenshot(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value      dest               = {0};
    mrb_value      image              = {0};
    struct RClass *klass              = {0};
    mrb_value      argument_values[1] = {0};

    IGNORE_RETURN mrb_get_args(mrb, "o", &dest);

    TypeCheckMrbObject(mrb, dest, "Rect", "Renderer.screenshot");

    klass              = mrb_class_get(mrb, "Image");
    argument_values[0] = dest;
    image              = mrb_obj_new(mrb, klass, 1, argument_values);

    return image;
}

PRIVATE
mrb_value self_get_names(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    int       count = 0;
    mrb_value array = {0};

    count = SDL_GetNumRenderDrivers();
    array = mrb_ary_new_capa(mrb, count);

    for(int i = 0;i < count;++i) {
        mrb_ary_push(mrb,
                     array,
                     mrb_str_new_cstr(mrb, SDL_GetRenderDriver(i)));
    }

    return array;
}

PRIVATE
mrb_value self_set_mode(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int mode   = SDL_LOGICAL_PRESENTATION_LETTERBOX;
    mrb_int width  = DEFAULT_WINDOW_WIDTH;
    mrb_int height = DEFAULT_WINDOW_HEIGHT;

    IGNORE_RETURN mrb_get_args(mrb, "|iii", &mode, &width, &height);

    if(!SDL_SetRenderLogicalPresentation(private_renderer, mode, width, height)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_get_dest(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    struct RClass *klass              = NULL;
    SDL_FRect      dest               = {0};
    mrb_value      argument_values[4] = {0};

    if(!SDL_GetRenderLogicalPresentationRect(private_renderer, &dest)) {
        RaiseRuntimeError(mrb);
    }

    klass              = mrb_class_get(mrb, "Rect");
    argument_values[0] = mrb_float_value(mrb, dest.x);
    argument_values[1] = mrb_float_value(mrb, dest.y);
    argument_values[2] = mrb_float_value(mrb, dest.w);
    argument_values[3] = mrb_float_value(mrb, dest.h);

    return mrb_obj_new(mrb, klass, 4, argument_values);
}

PUBLIC
void DefineRendererModule(mrb_state *mrb, SDL_Renderer *renderer) {
    struct RClass *module_renderer = NULL;

    private_renderer = renderer;

    SAVE_ARENA(mrb, arena_index);

    module_renderer = mrb_define_module(mrb, "Renderer");

    mrb_define_const(mrb, module_renderer, "FLIP_NONE",          mrb_int_value(mrb, SDL_FLIP_NONE));
    mrb_define_const(mrb, module_renderer, "FLIP_HORZ",          mrb_int_value(mrb, SDL_FLIP_HORIZONTAL));
    mrb_define_const(mrb, module_renderer, "FLIP_VERT",          mrb_int_value(mrb, SDL_FLIP_VERTICAL));
    mrb_define_const(mrb, module_renderer, "BLEND_NONE",         mrb_int_value(mrb, SDL_BLENDMODE_NONE));
    mrb_define_const(mrb, module_renderer, "BLEND_ALPHA",        mrb_int_value(mrb, SDL_BLENDMODE_BLEND));
    mrb_define_const(mrb, module_renderer, "BLEND_ADD",          mrb_int_value(mrb, SDL_BLENDMODE_ADD));
    mrb_define_const(mrb, module_renderer, "BLEND_MULTIPLY",     mrb_int_value(mrb, SDL_BLENDMODE_MOD));
    mrb_define_const(mrb, module_renderer, "MODE_DISABLED",      mrb_int_value(mrb, SDL_LOGICAL_PRESENTATION_DISABLED));
    mrb_define_const(mrb, module_renderer, "MODE_STRETCH",       mrb_int_value(mrb, SDL_LOGICAL_PRESENTATION_STRETCH));
    mrb_define_const(mrb, module_renderer, "MODE_LETTERBOX",     mrb_int_value(mrb, SDL_LOGICAL_PRESENTATION_LETTERBOX));
    mrb_define_const(mrb, module_renderer, "MODE_OVERSCAN",      mrb_int_value(mrb, SDL_LOGICAL_PRESENTATION_OVERSCAN));
    mrb_define_const(mrb, module_renderer, "MODE_INTEGER_SCALE", mrb_int_value(mrb, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE));

    mrb_define_module_function(mrb, module_renderer, "refresh",         self_refresh,      MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_renderer, "draw",            self_draw,         MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_renderer, "fill_rect",       self_fill_rect,    MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, module_renderer, "fill_point",      self_fill_point,   MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, module_renderer, "fill_line",       self_fill_line,    MRB_ARGS_REQ(3));
    mrb_define_module_function(mrb, module_renderer, "set_blend",       self_set_blend,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_renderer, "set_color",       self_set_color,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_renderer, "set_vsync",       self_set_vsync,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_renderer, "vsync?",          self_is_vsync,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_renderer, "name",            self_get_name,     MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_renderer, "max_size",        self_get_max_size, MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_renderer, "set_viewport",    self_set_viewport, MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_renderer, "save",            self_save,         MRB_ARGS_REQ(1)|MRB_ARGS_OPT(1));
    mrb_define_module_function(mrb, module_renderer, "set_pixel",       self_get_pixel,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, module_renderer, "take_screenshot", self_take_screenshot, MRB_ARGS_REQ(1)|MRB_ARGS_KEY(1, 1));
    mrb_define_module_function(mrb, module_renderer, "names",           self_get_names,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, module_renderer, "set_mode",        self_set_mode,     MRB_ARGS_OPT(3));
    mrb_define_module_function(mrb, module_renderer, "dest",            self_get_dest,     MRB_ARGS_NONE());

    RESTORE_ARENA(mrb, arena_index);
}
