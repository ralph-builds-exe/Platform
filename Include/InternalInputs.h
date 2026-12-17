// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Internal Inputs Subsystem Management
#ifndef INTERNAL_INPUTS_H
#define INTERNAL_INPUTS_H

#include "Native/Native.h"

// Initialization and Deinitialization Functions

PUBLIC
bool InitInputsSubsystem(bool disable);

PUBLIC
void QuitInputsSubsystem(void);

// Internal Pointer Getters

PUBLIC
SDL_Event *Event(void);

// Inputs Subsystem

PUBLIC
void DefineEventModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineKeyboardModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineKeyboardDeviceModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineGamepadButtonModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineGamepadAxisModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineGamepadTouchpadModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineGamepadDeviceModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineGamepadSensorModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineMouseDeviceModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineMouseButtonModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineMouseWheelModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineMouseMotionModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineAudioDeviceModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineCameraDeviceModule(mrb_state *mrb, SDL_Event *event);

PUBLIC
void DefineGamepadClass(mrb_state *mrb);

#endif // INTERNAL_INPUTS_H
