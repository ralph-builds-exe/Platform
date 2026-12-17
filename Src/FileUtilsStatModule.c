// MIT LICENSE - Copyright (c) Ralph Desir 2026
// Description: File Status Utility Methods
#include "Internal.h"

PRIVATE
mrb_value self_does_exist(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path   = {0};
    bool      status = false;

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    status = DoesExistFileUtils(mrb_str_to_cstr(mrb, path));
    if(!status) {
        // We don't need to report an error here, we just need the status
        // of the file's existence.
        IGNORE_RETURN SDL_ClearError();
    }

    return mrb_bool_value(status);
}

PRIVATE
mrb_value self_is_file(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    return mrb_bool_value(IsNormalFileUtils(mrb_str_to_cstr(mrb, path)));
}

PRIVATE
mrb_value self_is_folder(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    return mrb_bool_value(IsDirFileUtils(mrb_str_to_cstr(mrb, path)));
}

PRIVATE
mrb_value self_is_other(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    return mrb_bool_value(IsOtherFileUtils(mrb_str_to_cstr(mrb, path)));
}

PRIVATE
mrb_value self_get_size(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value external_path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &external_path);

    return mrb_int_value(mrb, GetSizeFileUtils(mrb_str_to_cstr(mrb, external_path)));
}

PRIVATE
mrb_value self_create_time(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    return mrb_int_value(mrb, CreateTimeFileUtils(mrb_str_to_cstr(mrb, path)));
}

PRIVATE
mrb_value self_modify_time(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    return mrb_int_value(mrb, ModifyTimeFileUtils(mrb_str_to_cstr(mrb, path)));
}

PRIVATE
mrb_value self_access_time(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    return mrb_int_value(mrb, AccessTimeFileUtils(mrb_str_to_cstr(mrb, path)));
}

PUBLIC
void DefineFileUtilsStatModule(mrb_state *mrb) {
    struct RClass *fileutils = NULL;
    struct RClass *stat      = NULL;

    SAVE_ARENA(mrb, arena_index);

    fileutils = mrb_module_get(mrb, "FileUtils");
    stat      = mrb_define_module_under(mrb, fileutils, "Stat");

    mrb_define_module_function(mrb, stat, "exist?",      self_does_exist,  MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "file?",       self_is_file,     MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "folder?",     self_is_folder,   MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "other?",      self_is_other,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "size",        self_get_size,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "length",      self_get_size,    MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "create_time", self_create_time, MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "modify_time", self_modify_time, MRB_ARGS_REQ(1));
    mrb_define_module_function(mrb, stat, "access_time", self_access_time, MRB_ARGS_REQ(1));

    RESTORE_ARENA(mrb, arena_index);
}
