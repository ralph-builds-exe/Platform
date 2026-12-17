// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: Internal General Subsystem Management
#ifndef INTERNALGENERAL_H
#define INTERNALGENERAL_H

#include "Native/Native.h"

// This number is arbitrary. Hopefully this is more than enough.
#define NATIVE_LOAD_COUNT_MAX 50

// Initialization and Deinitialization Functions

PUBLIC
bool InitFileInternal(const char *path, char *argv0);

PUBLIC
void QuitFileInternal(void);

PUBLIC
bool InitGeneralSubsystem(const char *path, int argument_counter, char **argument_values);

PUBLIC
void QuitGeneralSubsystem(void);

// General Functions

PUBLIC
int ArgumentCounter(void);

PUBLIC
char **ArgumentValues(void);

PUBLIC
char *AbsolutePath(const char *relative_path, char *resolved_path);

PUBLIC
bool NativeLoadBasic(mrb_state *mrb, const char *path);

PUBLIC
void NativeUnload(mrb_state *mrb);

// The following are defined in Src/InternalFile.c.

PUBLIC
bool IsPhysfsMounted(void);

PUBLIC
Buffer *GetFileBuffer(const char *path, BufferSize *get_size);

// General Subsystem

PUBLIC
void ExtendKernelModule(mrb_state *mrb,
                        int        argument_counter,
                        char      *argument_values[]);

PUBLIC
void DefineMathModule(mrb_state *mrb);

PUBLIC
void DefineFileClass(mrb_state *mrb);

PUBLIC
void DefineFileUtilsModule(mrb_state *mrb);

PUBLIC
void DefineFileUtilsStatModule(mrb_state *mrb);

PUBLIC
void DefineEnvironmentModule(mrb_state *mrb, SDL_Environment *environment);

PUBLIC
void DefineLogModule(mrb_state *mrb);

PUBLIC
void DefineTimerClass(mrb_state *mrb);

PUBLIC
void DefineTimeModule(mrb_state *mrb);

PUBLIC
void DefineProcessClass(mrb_state *mrb);

PUBLIC
void DefinePowerModule(mrb_state *mrb);

#endif // INTERNALGENERAL_H
