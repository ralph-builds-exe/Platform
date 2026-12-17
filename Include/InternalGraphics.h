// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Internal Graphics Subsystem Management
#ifndef INTERNAL_GRAPHICS_H
#define INTERNAL_GRAPHICS_H

#include "Native/Native.h"

#define DEFAULT_WINDOW_WIDTH  1280
#define DEFAULT_WINDOW_HEIGHT 720

typedef struct {
    double       angle;
    SDL_Texture *texture;
    int          flip;
    int          blend;
}Image, Sprite;

typedef struct {
    SDL_Camera  *device;
    SDL_Texture *texture;
}Camera;

// Misc Functions

PUBLIC
SDL_Surface *CreateSurfaceFromRenderer(SDL_Rect *rect);

PUBLIC
SDL_Surface *CreateSurfaceForImage(const char *path, SDL_Color *key);

PUBLIC
SDL_Surface *CreateSurfaceForScreenshot(SDL_Surface *screen, SDL_Color *key);

PUBLIC
bool SetColorKey(SDL_Surface *surface, SDL_Color *color);

PRIVATE SDL_INLINE
SDL_Color *ColorKeyFromKeywordArgument(mrb_value *kw_values) {
    SDL_Color *color_key = NULL;

    if(mrb_data_p(kw_values[0])) {
        const char *name = DATA_TYPE(kw_values[0])->struct_name;

        if(SDL_strcmp(name, "Color") == 0) {
            color_key = DATA_PTR(kw_values[0]);
        }
    }

    return color_key;
}

// Initialization and Deinitialization Functions

PUBLIC
bool InitGraphicsSubsystem(bool disable);

PUBLIC
void QuitGraphicsSubsystem(void);

// Internal Pointer Getters

PUBLIC
SDL_Window *Window(void);

PUBLIC
SDL_Renderer *Renderer(void);

// Image Class Functions

PUBLIC
bool UpdateImage(Image      *image,
                 SDL_FRect  *src,
                 SDL_FRect  *dest,
                 SDL_FPoint *center,
                 SDL_Color  *color);

// Graphics Subsystem

PUBLIC
void DefineWindowModule(mrb_state *mrb, SDL_Window *window);

PUBLIC
void DefineRendererModule(mrb_state *mrb, SDL_Renderer *renderer);

PUBLIC
void DefinePointClass(mrb_state *mrb);

PUBLIC
void DefineRectClass(mrb_state *mrb);

PUBLIC
void DefineColorClass(mrb_state *mrb);

PUBLIC
void DefineImageClass(mrb_state *mrb, SDL_Renderer *renderer);

PUBLIC
void DefineSpriteClass(mrb_state *mrb, SDL_Renderer *renderer);

PUBLIC
void DefineCameraClass(mrb_state *mrb, SDL_Renderer *renderer);

PUBLIC
void DefineCursorClass(mrb_state *mrb, SDL_Window *window);

#endif // INTERNAL_GRAPHICS_H
