// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Entry Point
#include "Internal.h"
#include "Array.c"
#include "Integer.c"
#include "Input.c"

#define GRAPHICS_ENABLED(environment) !SDL_GetEnvironmentVariable(environment, PLATFORM_NO_GRAPHICS_NAME)
#define INPUTS_ENABLED(environment)   !SDL_GetEnvironmentVariable(environment, PLATFORM_NO_INPUTS_NAME)
#define AUDIO_ENABLED(environment)    !SDL_GetEnvironmentVariable(environment, PLATFORM_NO_AUDIO_NAME)

PRIVATE SDL_INLINE
void ExtendArrayClass(mrb_state *mrb) {
    IGNORE_RETURN mrb_load_irep(mrb, Array_symbol);
}

PRIVATE SDL_INLINE
void ExtendIntegerClass(mrb_state *mrb) {
    IGNORE_RETURN mrb_load_irep(mrb, Integer_symbol);
}

PRIVATE SDL_INLINE
void DefineInputModule(mrb_state *mrb) {
    IGNORE_RETURN mrb_load_irep(mrb, Input_symbol);
}

int main(int argument_counter, char *argument_values[]) {
    bool             initialized  = false;
    bool             status_error = false;
    int              status_exit  = PLATFORM_EXIT_SUCCESS;
    SDL_Environment *environment  = NULL;
    SDL_Window      *window       = NULL;
    SDL_Renderer    *renderer     = NULL;
    MIX_Mixer       *mixer        = NULL;
    MIX_Track       **tracks      = NULL;
    SDL_Event       *event        = NULL;
    mrb_state       *mrb          = NULL;

    initialized = InitInternal(argument_counter, argument_values);
    if(initialized) {
        environment = Environment();
        window      = Window();
        renderer    = Renderer();
        mrb         = MrbState();
        mixer       = Mixer();
        tracks      = Tracks();
        event       = Event();

        ExtendArrayClass         (mrb);
        ExtendIntegerClass       (mrb);
        ExtendKernelModule       (mrb, argument_counter, argument_values);
        DefineMathModule         (mrb);
        DefineFileClass          (mrb);
        DefineFileUtilsModule    (mrb);
        DefineFileUtilsStatModule(mrb);
        DefineEnvironmentModule  (mrb, environment);
        DefineLogModule          (mrb);
        DefineTimerClass         (mrb);
        DefineTimeModule         (mrb);
        DefineProcessClass       (mrb);
        DefinePowerModule        (mrb);

        if(GRAPHICS_ENABLED(environment)) {
            DefineWindowModule  (mrb, window);
            DefineRendererModule(mrb, renderer);
            DefinePointClass    (mrb);
            DefineRectClass     (mrb);
            DefineColorClass    (mrb);
            DefineImageClass    (mrb, renderer);
            DefineSpriteClass   (mrb, renderer);
            DefineCameraClass   (mrb, renderer);
            DefineCursorClass   (mrb, window);
        }

        if(AUDIO_ENABLED(environment)) {
            DefineAudioRecorderClass(mrb);
            DefineMixerModule       (mrb);
            DefineSoundClass        (mrb, mixer, tracks);
            DefineLocationClass     (mrb);
        }

        if(INPUTS_ENABLED(environment)) {
            DefineEventModule          (mrb, event);
            DefineKeyboardModule       (mrb, event);
            DefineKeyboardDeviceModule (mrb, event);
            DefineGamepadDeviceModule  (mrb, event);
            DefineGamepadButtonModule  (mrb, event);
            DefineGamepadAxisModule    (mrb, event);
            DefineGamepadTouchpadModule(mrb, event);
            DefineGamepadSensorModule  (mrb, event);
            DefineMouseDeviceModule    (mrb, event);
            DefineMouseButtonModule    (mrb, event);
            DefineMouseMotionModule    (mrb, event);
            DefineMouseWheelModule     (mrb, event);
            DefineAudioDeviceModule    (mrb, event);
            DefineCameraDeviceModule   (mrb, event);
            DefineGamepadClass         (mrb);
            DefineInputModule          (mrb);
        }

        IGNORE_RETURN RunPlatform();
    }

    status_error = IsErrorSet();
    if(status_error) {
        HandleError();

        status_exit = PLATFORM_EXIT_FAILURE;
    }

    NativeUnload(mrb);
    QuitInternal();

    return status_exit;
}
