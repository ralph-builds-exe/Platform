// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: File Utility Methods
#include "Internal.h"

PRIVATE
mrb_value self_entries(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value   path             = {0};
    mrb_value   pattern          = mrb_str_new_lit(mrb, "*");
    char      **internal_entries = NULL;
    int         count            = 0;
    mrb_value   external_entries = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S|S", &path, &pattern);

    internal_entries = EntriesFileUtils(mrb_str_to_cstr(mrb, path),
                                        mrb_str_to_cstr(mrb, pattern),
                                        &count);
    if(!internal_entries) {
        RaiseRuntimeError(mrb);
    }

    SAVE_ARENA(mrb, outer_arena_index);

    external_entries = mrb_ary_new_capa(mrb, count);

    for(int i = 0;i < count;++i) {
        SAVE_ARENA(mrb, inner_arena_index);

        mrb_ary_push(mrb, external_entries, mrb_str_new_cstr(mrb, internal_entries[i]));

        RESTORE_ARENA(mrb, inner_arena_index);
    }

    RESTORE_ARENA(mrb, outer_arena_index);

    FreeBuffer(internal_entries);

    return external_entries;
}

PRIVATE
mrb_value self_copy(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value source      = {0};
    mrb_value destination = {0};

    IGNORE_RETURN mrb_get_args(mrb, "SS", &source, &destination);

    if(!SDL_CopyFile(mrb_str_to_cstr(mrb, source),
                     mrb_str_to_cstr(mrb, destination))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_make_folder(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    if(!SDL_CreateDirectory(mrb_str_to_cstr(mrb, path))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_current_folder(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_cwd = {0};
    char      *internal_cwd = NULL;

    internal_cwd = SDL_GetCurrentDirectory();
    if(!internal_cwd) {
        RaiseRuntimeError(mrb);
    }
    external_cwd = mrb_str_new_cstr(mrb, internal_cwd);

    FreeBuffer(internal_cwd);

    return external_cwd;
}

PRIVATE
mrb_value self_user_folder(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_int     directory = 0;
    const char *path      = NULL;

    IGNORE_RETURN mrb_get_args(mrb, "i", &directory);

    path = SDL_GetUserFolder(directory);
    if(!path) {
        // I'm assuming SDL sets the error(because they usually do), although that's not
        // stated in the docs:
        // https://wiki.libsdl.org/SDL3/SDL_GetUserFolder.
        RaiseRuntimeError(mrb);
    }

    return mrb_str_new_cstr(mrb, path);
}

PRIVATE
mrb_value self_base_path(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    return mrb_str_new_cstr(mrb, SDL_GetBasePath());
}

PRIVATE
mrb_value self_preference_path(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  organization  = {0};
    mrb_value  application   = {0};
    char      *internal_path = NULL;
    mrb_value  external_path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "SS", &organization, &application);

    internal_path = SDL_GetPrefPath(mrb_str_to_cstr(mrb, organization),
                                    mrb_str_to_cstr(mrb, application));
    if(!internal_path) {
        // I'm assuming SDL sets the error(because they usually do), although that's not
        // stated in the docs:
        // https://wiki.libsdl.org/SDL3/SDL_GetPrefPath.
        RaiseRuntimeError(mrb);
    }
    external_path = mrb_str_new_cstr(mrb, internal_path);

    FreeBuffer(internal_path);

    return external_path;
}

PRIVATE
mrb_value self_remove(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    if(!SDL_RemovePath(mrb_str_to_cstr(mrb, path))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_rename(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value source      = {0};
    mrb_value destination = {0};

    IGNORE_RETURN mrb_get_args(mrb, "SS", &source, &destination);

    if(!SDL_RenamePath(mrb_str_to_cstr(mrb, source),
                       mrb_str_to_cstr(mrb, destination))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value self_touch(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value  external_path = {0};
    char      *internal_path = NULL;
    File      *file          = NULL;
    int        mode          = -1;

    IGNORE_RETURN mrb_get_args(mrb, "S", &external_path);

    internal_path = mrb_str_to_cstr(mrb, external_path);
    if(DoesExistFileUtils(internal_path)) {
        mode = FILE_MODE_READ;
    }
    else {
        mode = FILE_MODE_WRITE;
        // We can disregard the error this time.
        IGNORE_RETURN SDL_ClearError();
    }

    file = OpenFile(internal_path, mode);
    if(!file) {
        RaiseRuntimeError(mrb);
    }

    if(!CloseFile(file)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PUBLIC
void DefineFileUtilsModule(mrb_state *mrb) {
    struct RClass *fileutils = NULL;

    SAVE_ARENA(mrb, arena_index);

    fileutils = mrb_define_module(mrb, "FileUtils");

    mrb_define_const(mrb, fileutils, "FOLDER_HOME",        mrb_int_value(mrb, SDL_FOLDER_HOME));
    mrb_define_const(mrb, fileutils, "FOLDER_DESKTOP",     mrb_int_value(mrb, SDL_FOLDER_DESKTOP));
    mrb_define_const(mrb, fileutils, "FOLDER_DOCUMENTS",   mrb_int_value(mrb, SDL_FOLDER_DOCUMENTS));
    mrb_define_const(mrb, fileutils, "FOLDER_DOWNLOADS",   mrb_int_value(mrb, SDL_FOLDER_DOWNLOADS));
    mrb_define_const(mrb, fileutils, "FOLDER_MUSIC",       mrb_int_value(mrb, SDL_FOLDER_MUSIC));
    mrb_define_const(mrb, fileutils, "FOLDER_PICTURES",    mrb_int_value(mrb, SDL_FOLDER_PICTURES));
    mrb_define_const(mrb, fileutils, "FOLDER_PUBLICSHARE", mrb_int_value(mrb, SDL_FOLDER_PUBLICSHARE));
    mrb_define_const(mrb, fileutils, "FOLDER_SAVEDGAMES",  mrb_int_value(mrb, SDL_FOLDER_SAVEDGAMES));
    mrb_define_const(mrb, fileutils, "FOLDER_SCREENSHOTS", mrb_int_value(mrb, SDL_FOLDER_SCREENSHOTS));
    mrb_define_const(mrb, fileutils, "FOLDER_TEMPLATES",   mrb_int_value(mrb, SDL_FOLDER_TEMPLATES));
    mrb_define_const(mrb, fileutils, "FOLDER_VIDEOS",      mrb_int_value(mrb, SDL_FOLDER_VIDEOS));

    mrb_define_module_function(mrb, fileutils, "entries",           self_entries,           MRB_ARGS_REQ(1)|MRB_ARGS_OPT(1));
    mrb_define_module_function(mrb, fileutils, "copy",              self_copy,              MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, fileutils, "make_folder",       self_make_folder,       MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, fileutils, "current_folder",    self_current_folder,    MRB_ARGS_NONE());
    mrb_define_module_function(mrb, fileutils, "user_folder",       self_user_folder,       MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, fileutils, "base_path",         self_base_path,         MRB_ARGS_NONE());
    mrb_define_module_function(mrb, fileutils, "preference_path",   self_preference_path,   MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, fileutils, "remove",            self_remove,            MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, fileutils, "rename",            self_rename,            MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, fileutils, "move",              self_rename,            MRB_ARGS_REQ(2));
    mrb_define_module_function(mrb, fileutils, "touch",             self_touch,             MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
