// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Master Internal Subsystems Management
#include "Internal.h"

#define USE_RUNTIME_ENVIRONMENT true
#define USED_BY_EXTERNAL_LIB

PRIVATE SDL_Environment *private_environment    = NULL;
PRIVATE const char      *private_physfs_archive = NULL;
PRIVATE const char      *private_start_path     = NULL;
PRIVATE const char      *private_no_graphics    = NULL;
PRIVATE const char      *private_no_inputs      = NULL;
PRIVATE const char      *private_no_audio       = NULL;
PRIVATE mrb_state       *private_mrb            = NULL;

// Misc Functions

PUBLIC
bool HasExtname(const char *path, const char *extname) {
    size_t path_len = 0;
    size_t ext_len  = 0;

    if(!path || !extname) {
        return false;
    }

    path_len = SDL_strlen(path);
    ext_len  = SDL_strlen(extname);

    if(ext_len == 0 || ext_len > path_len) {
        return false;
    }

    // Compare from the end of the path
    return (SDL_strcmp(path + path_len - ext_len, extname) == 0);
}

PUBLIC
void GUIDToString(SDL_GUID guid,
                  char    *ascii_string,
                  int      ascii_string_size) {
    return SDL_GUIDToString(guid, ascii_string, ascii_string_size);
}

PUBLIC
bool IsErrorSet(void) {
    return (SDL_strcmp(SDL_GetError(), "") != 0);
}

// Internal Pointer Getters

PUBLIC
mrb_state *MrbState(void) {
    SDL_assert(private_mrb);

    return private_mrb;
}

PUBLIC
SDL_Environment *Environment(void) {
    SDL_assert(private_environment);

    return private_environment;
}

// Error Handling Functions

PRIVATE
void ErrorWindow(SDL_Window *window) {

    if(!SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,
                                 SDL_GetWindowTitle(window),
                                 SDL_GetError(),
                                 window)) {

        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());

        IGNORE_RETURN SDL_ClearError();
    }
}

PUBLIC
void HandleError(void) {
    SDL_Window *window = Window();

    if(window) {
        ErrorWindow(window);
    }
    else {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());
    }
}

// Initialization and Deinitialization Functions

PRIVATE
bool InitEnvironment(void) {
    private_environment = SDL_CreateEnvironment(USE_RUNTIME_ENVIRONMENT);
    if(!private_environment) {
        return false;
    }

    private_physfs_archive = SDL_GetEnvironmentVariable(private_environment, PLATFORM_PHYSFS_ARCHIVE_NAME);
    private_start_path     = SDL_GetEnvironmentVariable(private_environment, PLATFORM_START_PATH_NAME);
    private_no_graphics    = SDL_GetEnvironmentVariable(private_environment, PLATFORM_NO_GRAPHICS_NAME);
    private_no_inputs      = SDL_GetEnvironmentVariable(private_environment, PLATFORM_NO_INPUTS_NAME);
    private_no_audio       = SDL_GetEnvironmentVariable(private_environment, PLATFORM_NO_AUDIO_NAME);

    if(!private_start_path) {
        private_start_path = DEFAULT_START_PATH;
    }

    return true;
}

PRIVATE
void QuitEnvironment(void) {
    SDL_DestroyEnvironment(private_environment);
}

USED_BY_EXTERNAL_LIB
void *mrb_basic_alloc_func(void *buf, size_t size) {
    if(size == 0) {
        FreeBuffer(buf);

        return NULL;
    }

    return ReallocBuffer(buf, size);
}

PRIVATE
bool InitMrbInstance(void) {
    private_mrb = mrb_open();
    if(!private_mrb) {
        IGNORE_RETURN SDL_SetError("mruby instance failed to initialize");

        return false;
    }

    return true;
}

PRIVATE
void QuitMrbInstance(void) {
    mrb_close(private_mrb);

    private_mrb = NULL;
}

PUBLIC
bool InitInternal(int argument_counter, char **argument_values) {

    if(!InitEnvironment()) {
        return false;
    }

    IGNORE_RETURN InitGeneralSubsystem(private_physfs_archive,
                                       argument_counter,
                                       argument_values);

    if(!InitGraphicsSubsystem(private_no_graphics)) {
        return false;
    }

    if(!InitInputsSubsystem(private_no_inputs)) {
        return false;
    }

    if(!InitAudioSubsystem(private_no_audio)) {
        return false;
    }

    if(!InitMrbInstance()) {
        return false;
    }

    return true;
}

PUBLIC
void QuitInternal(void) {
    QuitEnvironment();
    QuitMrbInstance();
    QuitInputsSubsystem();
    QuitAudioSubsystem();
    QuitGraphicsSubsystem();
    QuitGeneralSubsystem();
}

// Game Entry Point Functions

PUBLIC
bool RunPlatform(void) {
    char      *script = NULL;
    BufferSize size   = 0;

    SDL_assert(private_start_path);
    SDL_assert(private_mrb);

    script = GetFileBuffer(private_start_path, &size);
    if(!script) {
        return false;
    }

    if(HasExtname(private_start_path, ".rb")) {
        IGNORE_RETURN mrb_load_string(private_mrb, script);
    }
    else {
        SAVE_ARENA(private_mrb, arena_index);

        IGNORE_RETURN mrb_load_irep_buf(private_mrb, script, size);

        RESTORE_ARENA(private_mrb, arena_index);
    }

    FreeBuffer(script);

    if(private_mrb->exc) {
        SetErrorMrbState(private_mrb);

        return false;
    }

    return true;
}
