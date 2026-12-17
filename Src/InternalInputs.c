// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Internal Event Subsystem Management
#include "Internal.h"

PRIVATE SDL_Event *private_event           = NULL;
PRIVATE bool       private_events_disabled = false;

// Initialization and Deinitialization Functions

PUBLIC
bool InitInputsSubsystem(bool disable) {
    private_events_disabled = disable;

    if(disable) {
        IGNORE_RETURN SDL_SetError("Input Mode: %s", "(disabled)");

        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());

        IGNORE_RETURN SDL_ClearError();

        return true;
    }

    if(!SDL_InitSubSystem(SDL_INIT_EVENTS|SDL_INIT_GAMEPAD|SDL_INIT_HAPTIC)) {
        return false;
    }

    private_event = CallocBuffer(1, sizeof(SDL_Event));
    if(!private_event) {
        return false;
    }

    return true;
}

PUBLIC
void QuitInputsSubsystem(void) {
    FreeBuffer(private_event);
    SDL_QuitSubSystem(SDL_INIT_EVENTS|SDL_INIT_GAMEPAD|SDL_INIT_HAPTIC);

    private_event = NULL;
}

// Internal Pointer Getters

PUBLIC
SDL_Event *Event(void) {
    if(!private_events_disabled) {
        SDL_assert(private_event);
    }

    return private_event;
}
