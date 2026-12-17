// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Internal Window Subsystem Management
#include "Internal.h"

#define NORMAL_VSYNC 1

PRIVATE SDL_Window   *private_window          = NULL;
PRIVATE bool          private_window_disabled = false;
PRIVATE SDL_Renderer *private_renderer        = NULL;

// Misc Functions

PUBLIC
SDL_Surface *CreateSurfaceFromRenderer(SDL_Rect *rect) {
    SDL_Surface *surface = NULL;

    surface = SDL_RenderReadPixels(private_renderer, rect);
    if(!surface) {
        return NULL;
    }

    return surface;
}

PUBLIC
SDL_Surface *CreateSurfaceForImage(const char *path, SDL_Color *key) {
    SDL_Surface  *surface = NULL;
    BufferSize    size    = 0;
    char         *buf     = NULL;
    SDL_IOStream *io      = NULL;

    buf = GetFileBuffer(path, &size);
    if(!buf) {
        return NULL;
    }

    io = SDL_IOFromMem(buf, size);
    if(!io) {
        FreeBuffer(buf);

        return NULL;
    }

    if(HasExtname(path, ".bmp")) {
        surface = SDL_LoadBMP_IO(io, false);
    }

    if(HasExtname(path, ".png")) {
        surface = SDL_LoadPNG_IO(io, false);
    }

    if(!surface) {
        IGNORE_RETURN SDL_CloseIO(io);

        FreeBuffer(buf);

        return NULL;
    }

    if(!SDL_CloseIO(io)) {
        FreeBuffer(buf);

        return NULL;
    }

    FreeBuffer(buf);

    if(key) {
        if(!SetColorKey(surface, key)) {
            SDL_DestroySurface(surface);

            return NULL;
        }
    }

    return surface;
}

PUBLIC
SDL_Surface *CreateSurfaceForScreenshot(SDL_Surface *screen, SDL_Color *key) {
    SDL_Surface *surface = NULL;

    surface = SDL_CreateSurfaceFrom(screen->w,
                                    screen->h,
                                    screen->format,
                                    screen->pixels,
                                    screen->pitch);
    if(!surface) {
        return NULL;
    }

    if(key) {
        if(!SetColorKey(surface, key)) {
            SDL_DestroySurface(surface);

            return NULL;
        }
    }

    return surface;
}

PUBLIC
bool SetColorKey(SDL_Surface *surface, SDL_Color *color) {

    if(!SDL_SetSurfaceColorKey(surface, true, SDL_MapRGB(SDL_GetPixelFormatDetails(surface->format),
                                                         NULL,
                                                         color->r,
                                                         color->g,
                                                         color->b))) {
        return false;
    }

    return true;
}

// Initialization and Deinitialization Functions

PUBLIC
bool InitGraphicsSubsystem(bool disable) {
    private_window_disabled = disable;

    if(private_window_disabled) {
        IGNORE_RETURN SDL_SetError("Graphics Mode: %s", "(disabled)");

        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());

        IGNORE_RETURN SDL_ClearError();

        return true;
    }

    if(!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        return false;
    }

    if(!SDL_InitSubSystem(SDL_INIT_CAMERA)) {
        return false;
    }

    private_window = SDL_CreateWindow("",
                                      DEFAULT_WINDOW_WIDTH,
                                      DEFAULT_WINDOW_HEIGHT,
                                      SDL_WINDOW_HIDDEN);
    if(!private_window) {
        return false;
    }

    private_renderer = SDL_CreateRenderer(private_window, NULL);
    if(!private_renderer) {
        return false;
    }

    if(!SDL_SetRenderVSync(private_renderer, NORMAL_VSYNC)) {
        return false;
    }

    if(!SDL_SetRenderLogicalPresentation(private_renderer,
                                         DEFAULT_WINDOW_WIDTH,
                                         DEFAULT_WINDOW_HEIGHT,
                                         SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        return false;
    }

    return true;
}

PUBLIC
void QuitGraphicsSubsystem(void) {
    SDL_DestroyRenderer(private_renderer);
    SDL_DestroyWindow(private_window);
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    SDL_QuitSubSystem(SDL_INIT_CAMERA);

    private_renderer = NULL;
    private_window   = NULL;
}

// Internal Pointer Getters

PUBLIC
SDL_Window *Window(void) {
    if(!private_window_disabled) {
        SDL_assert(private_window);
    }

    return private_window;
}

PUBLIC
SDL_Renderer *Renderer(void) {
    if(!private_window_disabled) {
        SDL_assert(private_renderer);
    }

    return private_renderer;
}
