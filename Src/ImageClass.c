// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Represents 2D Static Textures
#include "Internal.h"

PRIVATE SDL_Renderer *private_renderer = NULL;

// Image Class Functions

PRIVATE
void DestroyImage(Image *image) {
    if(!image) {
        return;
    }

    if(image->texture) {
        SDL_DestroyTexture(image->texture);
    }

    FreeBuffer(image);
}

PRIVATE
Image *CreateImage(const char *path, SDL_Color *color_key) {
    Image       *image   = NULL;
    SDL_Surface *surface = NULL;

    image = CallocBuffer(1, sizeof(Image));
    if(!image) {
        return NULL;
    }

    surface = CreateSurfaceForImage(path, color_key);
    if(!surface) {
        DestroyImage(image);

        return NULL;
    }

    image->texture = SDL_CreateTextureFromSurface(private_renderer, surface);
    if(!image->texture) {
        SDL_DestroySurface(surface);

        DestroyImage(image);

        return NULL;
    }

    SDL_DestroySurface(surface);

    image->blend = SDL_BLENDMODE_BLEND;
    image->flip  = SDL_FLIP_NONE;
    image->angle = 0.0;

    return image;
}

PRIVATE
Image *CreateImageFromScreenshot(SDL_FRect *dest, SDL_Color *key) {
    Image       *image   = NULL;
    SDL_Surface *surface = NULL;
    SDL_Surface *screen  = NULL;
    SDL_Rect     source  = {0};

    image = CallocBuffer(1, sizeof(Image));
    if(!image) {
        return NULL;
    }

    source.x = dest->x;
    source.y = dest->y;
    source.w = dest->w;
    source.h = dest->h;

    screen = CreateSurfaceFromRenderer(&source);
    if(!screen) {
        DestroyImage(image);

        return NULL;
    }

    surface = CreateSurfaceForScreenshot(screen, key);
    if(!surface) {
        SDL_DestroySurface(screen);

        DestroyImage(image);

        return NULL;
    }

    image->texture = SDL_CreateTextureFromSurface(private_renderer, surface);
    if(!image->texture) {
        SDL_DestroySurface(screen);

        SDL_DestroySurface(surface);

        DestroyImage(image);

        return NULL;
    }

    SDL_DestroySurface(screen);
    SDL_DestroySurface(surface);

    image->blend = SDL_BLENDMODE_BLEND;
    image->flip  = SDL_FLIP_NONE;
    image->angle = 0.0;

    return image;
}

PUBLIC
bool UpdateImage(Image      *image,
                 SDL_FRect  *src,
                 SDL_FRect  *dest,
                 SDL_FPoint *center,
                 SDL_Color  *color) {
    bool status = true;

    status = SDL_SetTextureBlendMode(image->texture, image->blend);
    if(!status) {
        return false;
    }

    status = SDL_SetTextureAlphaMod(image->texture, color->a);
    if(!status) {
        return false;
    }

    status = SDL_SetTextureColorMod(image->texture,
                                    color->r,
                                    color->g,
                                    color->b);
    if(!status) {
        return false;
    }

    status = SDL_RenderTextureRotated(private_renderer,
                                      image->texture,
                                      src,
                                      dest,
                                      image->angle,
                                      center,
                                      image->flip);
    if(!status) {
        return false;
    }

    return true;
}

// Graphics Subsystem

PRIVATE
void SetInstanceVariableDest(mrb_state *mrb, mrb_value self, SDL_Texture *texture) {
    mrb_value argument_values[4] = {0};
    float     width              = 0.0;
    float     height             = 0.0;

    if(!SDL_GetTextureSize(texture, &width, &height)) {
        RaiseRuntimeError(mrb);
    }

    argument_values[0] = mrb_float_value(mrb, 0.0);
    argument_values[1] = mrb_float_value(mrb, 0.0);
    argument_values[2] = mrb_float_value(mrb, width);
    argument_values[3] = mrb_float_value(mrb, height);

    SetInstanceVariable(mrb, self, "@dest", MrbObjNew(mrb, "Rect", 4, argument_values));
}

PRIVATE
void SetInstanceVariableColor(mrb_state *mrb, mrb_value self) {
    mrb_value argument_values[4] = {0};

    argument_values[0] = mrb_int_value(mrb, 255);
    argument_values[1] = mrb_int_value(mrb, 255);
    argument_values[2] = mrb_int_value(mrb, 255);
    argument_values[3] = mrb_int_value(mrb, 255);

    SetInstanceVariable(mrb, self, "@color", MrbObjNew(mrb, "Color", 4, argument_values));
}

PRIVATE
void SetInstanceVariableCenter(mrb_state *mrb, mrb_value self) {
    mrb_value argument_values[4] = {0};

    argument_values[0] = mrb_float_value(mrb, 0.0);
    argument_values[1] = mrb_float_value(mrb, 0.0);

    SetInstanceVariable(mrb, self, "@center", MrbObjNew(mrb, "Point", 2, argument_values));
}

PRIVATE
void DupInstanceVariableDest(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@dest",
                        MrbObjDup(mrb, original, "@dest"));
}

PRIVATE
void DupInstanceVariableCenter(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@center",
                        mrb_obj_dup(mrb, GetInstanceVariable(mrb, original, "@center")));
}

PRIVATE
void DupInstanceVariableColor(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@color",
                        mrb_obj_dup(mrb, GetInstanceVariable(mrb, original, "@color")));
}

PRIVATE
void image_dispose(mrb_state *mrb, Buffer *image) {
    UNUSED_ARGUMENT mrb;

    DestroyImage(image);
}

PRIVATE struct mrb_data_type image_data = { "Image", image_dispose };

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    Image     *image             = NULL;
    mrb_value  dest              = {0};
    mrb_value  keyword_values[1] = {0};
    mrb_kwargs keyword_arguments = {0};
    mrb_sym    keyword_names[1]  = {0};
    SDL_Color *color_key         = NULL;

    keyword_names[0]  = mrb_intern_cstr(mrb, "color_key");
    keyword_values[0] = mrb_nil_value();

    keyword_arguments.num      = 1;
    keyword_arguments.required = 0;
    keyword_arguments.table    = keyword_names;
    keyword_arguments.values   = keyword_values;

    IGNORE_RETURN mrb_get_args(mrb, "o:", &dest, &keyword_arguments);

    color_key = ColorKeyFromKeywordArgument(keyword_values);

    if(mrb_string_p(dest)) {
        image = CreateImage(mrb_str_to_cstr(mrb, dest), color_key);
    }
    else {
        TypeCheckMrbObject(mrb, dest, "Rect", "Image");

        image = CreateImageFromScreenshot(DATA_PTR(dest), color_key);
    }

    if(!image) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariableDest  (mrb, self, image->texture);
    SetInstanceVariableCenter(mrb, self);
    SetInstanceVariableColor (mrb, self);

    DATA_PTR(self)  = image;
    DATA_TYPE(self) = &image_data;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {
    mrb_value  original = {0};
    Image     *source   = NULL;
    Image     *dest     = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "o", &original);

    source = DATA_PTR(original);
    dest   = mrb_calloc(mrb, 1, sizeof(Image));
    *dest  = *source;

    source->texture->refcount++;

    DupInstanceVariableDest(mrb, original, copy);
    DupInstanceVariableCenter     (mrb, original, copy);
    DupInstanceVariableColor      (mrb, original, copy);

    DATA_PTR(copy)  = dest;
    DATA_TYPE(copy) = DATA_TYPE(original);

    return copy;
}

PRIVATE
mrb_value update(mrb_state *mrb, mrb_value self) {

    if(!UpdateImage(DATA_PTR(self),
                    NULL,
                    DATA_PTR(GetInstanceVariable(mrb, self, "@dest")),
                    DATA_PTR(GetInstanceVariable(mrb, self, "@center")),
                    DATA_PTR(GetInstanceVariable(mrb, self, "@color")))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value dest(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@dest");
}

PRIVATE
mrb_value color(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@color");
}

PRIVATE
mrb_value center(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@center");
}

PRIVATE
mrb_value get_angle(mrb_state *mrb, mrb_value self) {
    Image *image = DATA_PTR(self);

    return mrb_float_value(mrb, image->angle);
}

PRIVATE
mrb_value get_flip(mrb_state *mrb, mrb_value self) {
    Image *image = DATA_PTR(self);

    return mrb_int_value(mrb, image->flip);
}

PRIVATE
mrb_value get_blend(mrb_state *mrb, mrb_value self) {
    Image *image = DATA_PTR(self);

    return mrb_int_value(mrb, image->blend);
}

PRIVATE
mrb_value set_angle(mrb_state *mrb, mrb_value self) {
    Image     *image = NULL;
    mrb_float  angle = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "f", &angle);

    image        = DATA_PTR(self);
    image->angle = angle;

    return mrb_float_value(mrb, image->angle);
}

PRIVATE
mrb_value set_flip(mrb_state *mrb, mrb_value self) {
    Image   *image = NULL;
    mrb_int  flip  = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &flip);

    image       = DATA_PTR(self);
    image->flip = flip;

    return mrb_int_value(mrb, image->flip);
}

PRIVATE
mrb_value set_blend(mrb_state *mrb, mrb_value self) {
    Image   *image = NULL;
    mrb_int  blend = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &blend);

    image        = DATA_PTR(self);
    image->blend = blend;

    return mrb_int_value(mrb, image->blend);
}

PUBLIC
void DefineImageClass(mrb_state *mrb, SDL_Renderer *renderer) {
    struct RClass *image = NULL;

    private_renderer = renderer;

    SAVE_ARENA(mrb, arena_index);

    image = mrb_define_class(mrb, "Image", mrb->object_class);
    SET_INSTANCE_TYPE(image);

    mrb_define_method(mrb, image, "initialize",      initialize,      MRB_ARGS_REQ(1)|MRB_ARGS_KEY(1, 1));
    mrb_define_method(mrb, image, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, image, "update",          update,          MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "dest",            dest,            MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "color",           color,           MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "center",          center,          MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "angle",           get_angle,       MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "flip",            get_flip,        MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "blend",           get_blend,       MRB_ARGS_NONE());
    mrb_define_method(mrb, image, "angle=",          set_angle,       MRB_ARGS_REQ(1));
    mrb_define_method(mrb, image, "flip=",           set_flip,        MRB_ARGS_REQ(1));
    mrb_define_method(mrb, image, "blend=",          set_blend,       MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
