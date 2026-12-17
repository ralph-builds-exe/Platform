// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Represents Camera Devices
#include "Internal.h"
#include "Camera.c"

PRIVATE SDL_Renderer *private_renderer = NULL;

// Camera Class Functions

PRIVATE
void DestroyCamera(Camera *camera) {
    if(!camera) {
        return;
    }

    SDL_CloseCamera(camera->device);
    FreeBuffer(camera);
}

PRIVATE
Camera *CreateCamera(SDL_CameraID which) {
    Camera      *camera = NULL;
    SDL_Surface *frame  = NULL;

    camera = CallocBuffer(1, sizeof(Camera));
    if(!camera) {
        return NULL;
    }

    camera->device = SDL_OpenCamera(which, NULL);
    if(!camera->device) {
        DestroyCamera(camera);
        return NULL;
    }

    while(!(frame = SDL_AcquireCameraFrame(camera->device, NULL))) {
        SDL_Delay(1);
    }

    camera->texture = SDL_CreateTexture(private_renderer,
                                        frame->format,
                                        SDL_TEXTUREACCESS_STREAMING,
                                        frame->w,
                                        frame->h);
    if(!camera->texture) {
        DestroyCamera(camera);
        return NULL;
    }

    SDL_ReleaseCameraFrame(camera->device, frame);

    return camera;
}

PRIVATE
bool UpdateCamera(Camera *camera, Uint64 *timestamp) {
    SDL_Surface *frame = NULL;

    while((frame = SDL_AcquireCameraFrame(camera->device, timestamp))) {

        if(!SDL_UpdateTexture(camera->texture, NULL, frame->pixels, frame->pitch)) {
            return false;
        }

        SDL_ReleaseCameraFrame(camera->device, frame);
    }

    return true;
}

PRIVATE SDL_INLINE
void DrawCameraFrame(SDL_Texture *texture, SDL_FRect *dest) {
    SDL_RenderTexture(private_renderer, texture, NULL, dest);
}

PRIVATE
bool SaveCameraFrame(SDL_Camera *device, SDL_Surface *frame, const char *path) {
    if(!SDL_SaveBMP(frame, path)) {
        return false;
    }

    SDL_ReleaseCameraFrame(device, frame);

    return true;
}

PRIVATE
SDL_Surface *GetLatestCameraFrame(Camera *camera, Uint64 *timestamp) {
    SDL_Surface *frame    = NULL;
    SDL_Surface *latest   = NULL;

    // 1. Drain any stale frames
    while((frame = SDL_AcquireCameraFrame(camera->device, timestamp)) != NULL) {
        SDL_ReleaseCameraFrame(camera->device, frame);
    }

    // 2. Wait for ONE new frame
    while(!frame) {
        frame = SDL_AcquireCameraFrame(camera->device, timestamp);
        if(!frame) {
            SDL_Delay(1);
        }
    }

    latest = frame;

    while((frame = SDL_AcquireCameraFrame(camera->device, timestamp)) != NULL) {
        if(latest) {
            SDL_ReleaseCameraFrame(camera->device, latest);
        }
        latest = frame;
    }

    return latest;
}

// Graphics Subsystem

PRIVATE
mrb_value self_ids(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    SDL_CameraID *ids   = NULL;
    int           count = 0;
    mrb_value     array = {0};

    ids = SDL_GetCameras(&count);
    if(!ids) {
        RaiseRuntimeError(mrb);
    }

    array = mrb_ary_new_capa(mrb, count);

    for(int i = 0;i < count;++i) {
        mrb_ary_push(mrb, array, mrb_int_value(mrb, ids[i]));
    }

    FreeBuffer(ids);

    return array;
}

PRIVATE
mrb_value self_name(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int id = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &id);

    return mrb_str_new_cstr(mrb, SDL_GetCameraName(id));
}

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    Camera     *camera        = NULL;
    mrb_int     which         = 0;
    mrb_value   external_name = {0};
    const char *internal_name = NULL;
    mrb_value   dest          = {0};

    IGNORE_RETURN mrb_get_args(mrb, "io", &which, &dest);

    if(mrb_type(dest) != MRB_TT_CDATA) {
        IGNORE_RETURN SDL_SetError("Camera expected an Rect object");

        RaiseTypeError(mrb);
    }

    camera = CreateCamera(which);
    if(!camera) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariable(mrb, self, "@is_closed", mrb_nil_value());

    SetInstanceVariable(mrb, self, "@dest", dest);

    internal_name = SDL_GetCameraName(which);
    if(!internal_name) {
        DestroyCamera(camera);
        RaiseRuntimeError(mrb);
    }
    external_name = mrb_str_new_cstr(mrb, internal_name);

    SetInstanceVariable(mrb, self, "@name", external_name);

    SetInstanceVariable(mrb, self, "@id", mrb_int_value(mrb, which));

    DATA_PTR(self) = camera;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {

    IGNORE_RETURN SDL_SetError("Camera cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}

#define RAISE_RUNTIME_IF_CLOSED(camera) \
    if(!camera) {\
        IGNORE_RETURN SDL_SetError("Camera is closed");\
        RaiseRuntimeError(mrb);\
    }

PRIVATE
mrb_value close(mrb_state *mrb, mrb_value self) {
    Camera *camera = NULL;

    camera = DATA_PTR(self);
    RAISE_RUNTIME_IF_CLOSED(camera);

    DestroyCamera(camera);

    DATA_PTR(self) = NULL;

    SetInstanceVariable(mrb, self, "@is_closed", mrb_true_value());

    return mrb_nil_value();
}

PRIVATE
mrb_value is_closed(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@is_closed");
}

PRIVATE
mrb_value permission(mrb_state *mrb, mrb_value self) {
    Camera *camera = DATA_PTR(self);

    RAISE_RUNTIME_IF_CLOSED(camera);

    return mrb_int_value(mrb, SDL_GetCameraPermissionState(camera->device));
}

PRIVATE
mrb_value position(mrb_state *mrb, mrb_value self) {
    return mrb_int_value(mrb,
                         SDL_GetCameraPosition(GetInstanceVariableInt(mrb, self, "@id")));
}

PRIVATE
mrb_value name(mrb_state *mrb, mrb_value self) {
    Camera *camera = DATA_PTR(self);

    RAISE_RUNTIME_IF_CLOSED(camera);

    return GetInstanceVariable(mrb, self, "@name");
}

PRIVATE
mrb_value save(mrb_state *mrb, mrb_value self) {
    Camera   *camera = NULL;
    mrb_value path   = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    camera = DATA_PTR(self);
    RAISE_RUNTIME_IF_CLOSED(camera);

    // To understand GetLatestCameraFrame() see:
    // https://wiki.libsdl.org/SDL3/CategoryCamera#camera-gotchas
    if(!SaveCameraFrame(camera->device, GetLatestCameraFrame(camera, NULL), mrb_str_to_cstr(mrb, path))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, 0);
}

PRIVATE
mrb_value update(mrb_state *mrb, mrb_value self) {
    Camera *camera = NULL;

    IGNORE_RETURN mrb;

    camera = DATA_PTR(self);
    RAISE_RUNTIME_IF_CLOSED(camera);

    if(!UpdateCamera(camera, NULL)) {
        RaiseRuntimeError(mrb);
    }

    DrawCameraFrame(camera->texture, DATA_PTR(GetInstanceVariable(mrb, self, "@dest")));

    return mrb_nil_value();
}

PUBLIC
void DefineCameraClass(mrb_state *mrb, SDL_Renderer *renderer) {
    struct RClass *camera = NULL;

    private_renderer = renderer;

    SAVE_ARENA(mrb, arena_index);

    camera = mrb_define_class(mrb, "Camera", mrb->object_class);

    mrb_define_const(mrb, camera, "PERMISSION_DENIED",   mrb_int_value(mrb, SDL_CAMERA_PERMISSION_STATE_DENIED));
    mrb_define_const(mrb, camera, "PERMISSION_PENDING",  mrb_int_value(mrb, SDL_CAMERA_PERMISSION_STATE_PENDING));
    mrb_define_const(mrb, camera, "PERMISSION_APPROVED", mrb_int_value(mrb, SDL_CAMERA_PERMISSION_STATE_APPROVED));
    mrb_define_const(mrb, camera, "POSITION_UNKNOWN",    mrb_int_value(mrb, SDL_CAMERA_POSITION_UNKNOWN));
    mrb_define_const(mrb, camera, "POSITION_FRONT",      mrb_int_value(mrb, SDL_CAMERA_POSITION_FRONT_FACING));
    mrb_define_const(mrb, camera, "POSITION_BACK",       mrb_int_value(mrb, SDL_CAMERA_POSITION_BACK_FACING));

    mrb_define_class_method(mrb, camera, "ids",  self_ids,  MRB_ARGS_NONE());
    mrb_define_class_method(mrb, camera, "name", self_name, MRB_ARGS_REQ(1));

    mrb_define_method(mrb, camera, "initialize",      initialize,      MRB_ARGS_REQ(2));
    mrb_define_method(mrb, camera, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, camera, "close",           close,           MRB_ARGS_NONE());
    mrb_define_method(mrb, camera, "closed?",         is_closed,       MRB_ARGS_NONE());
    mrb_define_method(mrb, camera, "permission",      permission,      MRB_ARGS_NONE());
    mrb_define_method(mrb, camera, "position",        position,        MRB_ARGS_NONE());
    mrb_define_method(mrb, camera, "name",            name,            MRB_ARGS_NONE());
    mrb_define_method(mrb, camera, "save",            save,            MRB_ARGS_REQ(1));
    mrb_define_method(mrb, camera, "update",          update,          MRB_ARGS_NONE());
    // FIXME: A timestamp can be gotten from SDL_AcquireCameraFrame() but it returns 0 on error.
    // FIXME: I have not been able to diagnose the cause of the problem.
    //mrb_define_method(mrb, camera, "timestamp",       timestamp,       MRB_ARGS_NONE());

    IGNORE_RETURN mrb_load_irep(mrb, Camera_symbol);

    RESTORE_ARENA(mrb, arena_index);
}
