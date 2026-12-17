// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Represents Texture Atlases
#include "Internal.h"

PRIVATE SDL_Renderer *private_renderer = NULL;

// Sprite Class Functions

PRIVATE
void DestroySprite(Sprite *sprite) {
    if(!sprite) {
        return;
    }

    FreeBuffer(sprite);
}

PRIVATE
Sprite *CreateSprite(Image *image) {
    Sprite *sprite = NULL;

    sprite = CallocBuffer(1, sizeof(Sprite));
    if(!sprite) {
        return NULL;
    }

    sprite->texture = image->texture;
    sprite->blend   = image->blend;

    return sprite;
}

// Graphics Subsystem

PRIVATE
void SetInstanceVariableImage(mrb_state *mrb, mrb_value self, mrb_value image) {
    SetInstanceVariable(mrb, self, "@image", image);
}

PRIVATE
mrb_value GetDestAttribute(mrb_state *mrb, mrb_value image, const char *method_name) {
    return mrb_funcall(mrb, mrb_funcall(mrb, image, "dest", 0), method_name, 0);
}

PRIVATE
void SetInstanceVariableSource(mrb_state *mrb, mrb_value self, float width, float height) {
    mrb_value argument_values[4] = {0};

    argument_values[0] = mrb_float_value(mrb, 0.0);
    argument_values[1] = mrb_float_value(mrb, 0.0);
    argument_values[2] = mrb_float_value(mrb, width);
    argument_values[3] = mrb_float_value(mrb, height);

    SetInstanceVariable(mrb,
                        self,
                        "@source",
                        MrbObjNew(mrb, "Rect", 4, argument_values));
}

PRIVATE
void SetInstanceVariableDest(mrb_state *mrb, mrb_value self, float width, float height) {
    mrb_value argument_values[4] = {0};

    argument_values[0] = mrb_float_value(mrb, 0.0);
    argument_values[1] = mrb_float_value(mrb, 0.0);
    argument_values[2] = mrb_float_value(mrb, width);
    argument_values[3] = mrb_float_value(mrb, height);

    SetInstanceVariable(mrb,
                        self,
                        "@dest",
                        MrbObjNew(mrb, "Rect", 4, argument_values));
}

PRIVATE
mrb_value GetColorAttribute(mrb_state *mrb, mrb_value image, const char *method_name) {
    return mrb_funcall(mrb, mrb_funcall(mrb, image, "color", 0), method_name, 0);
}

PRIVATE
void SetInstanceVariableColor(mrb_state *mrb, mrb_value self, SDL_Color color) {
    mrb_value argument_values[4] = {0};

    argument_values[0] = mrb_int_value(mrb, color.r);
    argument_values[1] = mrb_int_value(mrb, color.g);
    argument_values[2] = mrb_int_value(mrb, color.b);
    argument_values[3] = mrb_int_value(mrb, color.a);

    SetInstanceVariable(mrb,
                        self,
                        "@color",
                        MrbObjNew(mrb, "Color", 4, argument_values));
}

PRIVATE
mrb_value GetCenterAttribute(mrb_state *mrb, mrb_value image, const char *method_name) {
    return mrb_funcall(mrb, mrb_funcall(mrb, image, "center", 0), method_name, 0);
}

PRIVATE
void SetInstanceVariableCenter(mrb_state *mrb, mrb_value self, float x, float y) {
    mrb_value argument_values[2] = {0};

    argument_values[0] = mrb_float_value(mrb, x);
    argument_values[1] = mrb_float_value(mrb, y);

    SetInstanceVariable(mrb,
                        self,
                        "@center",
                        MrbObjNew(mrb, "Point", 2, argument_values));
}

PRIVATE
void DupInstanceVariableImage(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@image",
                        MrbObjDup(mrb, original, "@image"));
}

PRIVATE
void DupInstanceVariableSource(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@source",
                        MrbObjDup(mrb, original, "@source"));
}

PRIVATE
void DupInstanceVariableDest(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@dest",
                        MrbObjDup(mrb, original, "@dest"));
}

PRIVATE
void DupInstanceVariableColor(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@color",
                        MrbObjDup(mrb, original, "@color"));
}

PRIVATE
void DupInstanceVariableCenter(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@center",
                        MrbObjDup(mrb, original, "@center"));
}

PRIVATE
void DupInstanceVariableBlend(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@blend",
                        MrbObjDup(mrb, original, "@center"));
}

PRIVATE
void DupInstanceVariableAngle(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@angle",
                        MrbObjDup(mrb, original, "@angle"));
}

PRIVATE
void DupInstanceVariableFlip(mrb_state *mrb, mrb_value original, mrb_value copy) {
    SetInstanceVariable(mrb,
                        copy,
                        "@flip",
                        MrbObjDup(mrb, original, "@flip"));
}

PRIVATE
void sprite_dispose(mrb_state *mrb, Buffer *sprite) {
    UNUSED_ARGUMENT mrb;

    DestroySprite(sprite);
}

PRIVATE struct mrb_data_type sprite_data = { "Sprite", sprite_dispose };

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    Sprite   *sprite         = NULL;
    Image    *internal_image = NULL;
    mrb_value external_image = {0};
    mrb_int   horz           = 0;
    mrb_int   vert           = 0;
    float     image_width    = 0.0;
    float     image_height   = 0.0;
    SDL_Color image_color    = {0};
    float     image_center_x = 0.0;
    float     image_center_y = 0.0;

    IGNORE_RETURN mrb_get_args(mrb, "iio", &horz, &vert, &external_image);

    TypeCheckMrbObject(mrb, external_image, "Image", "Sprite");

    internal_image = DATA_PTR(external_image);
    sprite         = CreateSprite(internal_image);
    if(!sprite) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariableImage(mrb, self, external_image);

    image_width  = mrb_float(GetDestAttribute(mrb, external_image, "width"));
    image_height = mrb_float(GetDestAttribute(mrb, external_image, "height"));

    image_width  = image_width  / horz;
    image_height = image_height / vert;

    SetInstanceVariableSource(mrb, self, image_width, image_height);
    SetInstanceVariableDest  (mrb, self, image_width, image_height);

    image_color.r = mrb_int(mrb, GetColorAttribute(mrb, external_image, "red"));
    image_color.g = mrb_int(mrb, GetColorAttribute(mrb, external_image, "green"));
    image_color.b = mrb_int(mrb, GetColorAttribute(mrb, external_image, "blue"));
    image_color.a = mrb_int(mrb, GetColorAttribute(mrb, external_image, "alpha"));

    SetInstanceVariableColor(mrb, self, image_color);

    image_center_x = mrb_float(GetCenterAttribute(mrb, external_image, "x"));
    image_center_y = mrb_float(GetCenterAttribute(mrb, external_image, "y"));

    SetInstanceVariableCenter(mrb, self, image_center_x, image_center_y);

    SetInstanceVariable(mrb, self, "@angle", mrb_float_value(mrb, internal_image->angle));
    SetInstanceVariable(mrb, self, "@flip",  mrb_int_value  (mrb, internal_image->flip));
    SetInstanceVariable(mrb, self, "@blend", mrb_int_value  (mrb, internal_image->blend));

    DATA_PTR(self)  = sprite;
    DATA_TYPE(self) = &sprite_data;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {
    mrb_value  original = {0};
    Image     *source   = NULL;
    Image     *dest     = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "o", &original);

    source = DATA_PTR(original);
    dest   = mrb_calloc(mrb, 1, sizeof(Sprite));
    *dest  = *source;

    DupInstanceVariableImage (mrb, original, copy);
    DupInstanceVariableSource(mrb, original, copy);
    DupInstanceVariableDest  (mrb, original, copy);
    DupInstanceVariableColor (mrb, original, copy);
    DupInstanceVariableCenter(mrb, original, copy);
    DupInstanceVariableBlend (mrb, original, copy);
    DupInstanceVariableAngle (mrb, original, copy);
    DupInstanceVariableFlip  (mrb, original, copy);

    DATA_PTR(copy)  = dest;
    DATA_TYPE(copy) = DATA_TYPE(original);

    return copy;
}

PRIVATE
mrb_value update(mrb_state *mrb, mrb_value self) {

    if(!UpdateImage(DATA_PTR(self),
                    DATA_PTR(GetInstanceVariable(mrb, self, "@source")),
                    DATA_PTR(GetInstanceVariable(mrb, self, "@dest")),
                    DATA_PTR(GetInstanceVariable(mrb, self, "@center")),
                    DATA_PTR(GetInstanceVariable(mrb, self, "@color")))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value src(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@source");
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
    return GetInstanceVariable(mrb, self, "@angle");
}

PRIVATE
mrb_value get_flip(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@flip");
}

PRIVATE
mrb_value get_blend(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@blend");
}

PRIVATE
mrb_value set_angle(mrb_state *mrb, mrb_value self) {
    Sprite    *sprite = NULL;
    mrb_float  angle  = 0.0;
    mrb_value  value  = {0};

    IGNORE_RETURN mrb_get_args(mrb, "f", &angle);

    sprite        = DATA_PTR(self);
    sprite->angle = angle;
    value         = mrb_float_value(mrb, sprite->angle);

    SetInstanceVariable(mrb, self, "@angle", value);

    return value;
}

PRIVATE
mrb_value set_flip(mrb_state *mrb, mrb_value self) {
    Sprite    *sprite = NULL;
    mrb_int    flip   = 0;
    mrb_value  value  = {0};

    IGNORE_RETURN mrb_get_args(mrb, "i", &flip);

    sprite       = DATA_PTR(self);
    sprite->flip = flip;
    value        = mrb_int_value(mrb, sprite->flip);

    SetInstanceVariable(mrb, self, "@flip", value);

    return value;
}

PRIVATE
mrb_value set_blend(mrb_state *mrb, mrb_value self) {
    Sprite    *sprite = NULL;
    mrb_int    blend  = 0;
    mrb_value  value  = {0};

    IGNORE_RETURN mrb_get_args(mrb, "i", &blend);

    sprite        = DATA_PTR(self);
    sprite->blend = blend;
    value         = mrb_int_value(mrb, sprite->blend);

    SetInstanceVariable(mrb, self, "@blend", value);

    return value;
}

PUBLIC
void DefineSpriteClass(mrb_state *mrb, SDL_Renderer *renderer) {
    struct RClass *sprite = NULL;

    private_renderer = renderer;

    SAVE_ARENA(mrb, arena_index);

    sprite = mrb_define_class(mrb, "Sprite", mrb->object_class);
    SET_INSTANCE_TYPE(sprite);

    mrb_define_method(mrb, sprite, "initialize",      initialize,      MRB_ARGS_REQ(3));
    mrb_define_method(mrb, sprite, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, sprite, "update",          update,          MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "src",             src,             MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "dest",            dest,            MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "color",           color,           MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "center",          center,          MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "angle",           get_angle,       MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "flip",            get_flip,        MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "blend",           get_blend,       MRB_ARGS_NONE());
    mrb_define_method(mrb, sprite, "angle=",          set_angle,       MRB_ARGS_REQ(1));
    mrb_define_method(mrb, sprite, "flip=",           set_flip,        MRB_ARGS_REQ(1));
    mrb_define_method(mrb, sprite, "blend=",          set_blend,       MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
