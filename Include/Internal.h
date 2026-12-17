// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Master Header For Internal Subsystems

#ifndef INTERNAL_H
#define INTERNAL_H

#include "InternalGeneral.h"
#include "InternalGraphics.h"
#include "InternalAudio.h"
#include "InternalInputs.h"

// Misc Functions

PUBLIC
bool HasExtname(const char *path, const char *extname);

PUBLIC
void GUIDToString(SDL_GUID guid,
                  char    *ascii_string,
                  int      ascii_string_size);

// Error Handling Functions

PUBLIC
bool IsErrorSet(void);

PUBLIC
void HandleError(void);

// Internal Pointer Getters

PUBLIC
mrb_state *MrbState(void);

PUBLIC
SDL_Environment *Environment(void);

// Initialization and Deinitialization Functions

PUBLIC
bool InitInternal(int argument_counter, char **argument_values);

PUBLIC
void QuitInternal(void);

// Entry Point Functions

PUBLIC
bool RunPlatform(void);

#endif /*INTERNAL_H*/
