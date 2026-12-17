// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Internal General Subsystem Management
#include "Internal.h"
#include <stdlib.h> // For realpath(). -D _GNU_SOURCE is passed for this.
#include <errno.h>

PRIVATE int    private_game_argument_counter = 0;
PRIVATE char **private_game_argument_values = NULL;

typedef bool (*NativeEntryPointFunc)(mrb_state *, SDL_Window *, SDL_Renderer *, SDL_Event *);
typedef void (*NativeExitPointFunc) (mrb_state *);

PRIVATE Uint8                private_native_load_count                      = 0;
PRIVATE SDL_SharedObject    *private_ext_handle[NATIVE_LOAD_COUNT_MAX]      = {0};
PRIVATE NativeExitPointFunc  PrivateNativeExitPoints[NATIVE_LOAD_COUNT_MAX] = {0};

// Initialization and Deinitialization Functions

PUBLIC
bool InitGeneralSubsystem(const char *path, int argument_counter, char **argument_values) {
    private_game_argument_counter = argument_counter;
    private_game_argument_values = argument_values;

    IGNORE_RETURN InitFileInternal(path, *argument_values);

    return true;
}

PUBLIC
void QuitGeneralSubsystem(void) {
    QuitFileInternal();
}

// General Functions

PUBLIC
int ArgumentCounter(void) {
    return private_game_argument_counter;
}

PUBLIC
char **ArgumentValues(void) {
    return private_game_argument_values;
}

PUBLIC
char *AbsolutePath(const char *relative_path, char *resolved_path) {
    char *status = NULL;

    status = realpath(relative_path, resolved_path);
    if(!status) {
        IGNORE_RETURN SDL_SetError("%s: %s", relative_path, strerror(errno));

        return NULL;
    }

    return status;
}

PUBLIC
bool NativeLoadBasic(mrb_state *mrb, const char *path) {
    NativeEntryPointFunc  NativeEntryPoint = NULL;
    SDL_Window           *window           = Window();
    SDL_Renderer         *renderer         = Renderer();
    SDL_Event            *event            = Event();

    if(private_native_load_count > NATIVE_LOAD_COUNT_MAX) {
        IGNORE_RETURN SDL_SetError("You are limited to %d extensions", NATIVE_LOAD_COUNT_MAX);

        return false;
    }

    private_ext_handle[private_native_load_count] = SDL_LoadObject(path);
    if(!private_ext_handle[private_native_load_count]) {
        return false;
    }

    NativeEntryPoint = (NativeEntryPointFunc)SDL_LoadFunction(private_ext_handle[private_native_load_count],
                                                              "NativeEntryPoint");
    if(!NativeEntryPoint) {
        return false;
    }

    PrivateNativeExitPoints[private_native_load_count] = (NativeExitPointFunc)SDL_LoadFunction(private_ext_handle[private_native_load_count],
                                                                                               "NativeExitPoint");
    if(!PrivateNativeExitPoints[private_native_load_count]) {
        IGNORE_RETURN SDL_SetError("The exit procedure(%s) was not set for %s", "NativeExitPoint", path);

        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());

        IGNORE_RETURN SDL_ClearError();
    }

    if(!NativeEntryPoint(mrb, window, renderer, event)) {
        return false;
    }

    ++private_native_load_count;

    return true;
}

PUBLIC
void NativeUnload(mrb_state *mrb) {
    for(int i = 0;i < private_native_load_count;++i) {
        PrivateNativeExitPoints[i](mrb);
    }
}
