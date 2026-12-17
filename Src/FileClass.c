// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Represent Files On A Filesystem

#include "Internal.h"
#include "File.c"

PRIVATE
mrb_value self_is_archive(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT self;

    return mrb_bool_value(IsPhysfsMounted());
}

PRIVATE
mrb_value self_set_write_directory(mrb_state *mrb, mrb_value self) {
    UNUSED_ARGUMENT self;

    mrb_value path = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S", &path);

    if(!PHYSFS_setWriteDir(mrb_str_to_cstr(mrb, path))) {
        SetErrorPhysfs();
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value initialize(mrb_state *mrb, mrb_value self) {
    File      *file = NULL;
    mrb_value  path = {0};
    mrb_int    mode = 0;

    IGNORE_RETURN mrb_get_args(mrb, "Si", &path, &mode);

    file = OpenFile(mrb_str_to_cstr(mrb, path), mode);
    if(!file) {
        RaiseRuntimeError(mrb);
    }

    SetInstanceVariable(mrb, self, "@is_closed", mrb_nil_value());

    DATA_PTR(self) = file;

    return self;
}

PRIVATE
mrb_value initialize_copy(mrb_state *mrb, mrb_value copy) {
    UNUSED_ARGUMENT mrb;
    UNUSED_ARGUMENT copy;

    IGNORE_RETURN SDL_SetError("File cannot be copied");
    RaiseRuntimeError(mrb);

    return copy;
}

PRIVATE
mrb_value close(mrb_state *mrb, mrb_value self) {

    if(!CloseFile(DATA_PTR(self))) {
        RaiseRuntimeError(mrb);
    }

    DATA_PTR(self) = NULL;

    SetInstanceVariable(mrb, self, "@is_closed", mrb_true_value());

    return mrb_nil_value();
}

PRIVATE
mrb_value is_closed(mrb_state *mrb, mrb_value self) {
    return GetInstanceVariable(mrb, self, "@is_closed");
}

PRIVATE
mrb_value size(mrb_state *mrb, mrb_value self) {
    return mrb_int_value(mrb, GetFileSize(DATA_PTR(self)));
}

PRIVATE
mrb_value read(mrb_state *mrb, mrb_value self) {
    File      *file   = DATA_PTR(self);
    char      *buffer = NULL;
    mrb_int    size   = 0;
    mrb_value  string = {0};

    IGNORE_RETURN mrb_get_args(mrb, "|i", &size);

    if(size == 0) {
        size = GetFileSize(file);
        if(size == -1) {
            RaiseRuntimeError(mrb);
        }
    }

    buffer = mrb_calloc(mrb, size, sizeof(char));
    size   = ReadFile(file, buffer, size);
    if(size == -1) {
        RaiseRuntimeError(mrb);
    }

    string = mrb_str_new(mrb, buffer, size);
    mrb_free(mrb, buffer);

    return string;
}

PRIVATE
mrb_value write(mrb_state *mrb, mrb_value self) {
    File      *file   = DATA_PTR(self);
    char      *buffer = NULL;
    mrb_int    size   = -1;
    mrb_value  string = {0};

    IGNORE_RETURN mrb_get_args(mrb, "S|i", &string, &size);

    buffer = RSTRING_PTR(string);
    if(size == -1) {
        size = RSTRING_LEN(string);
    }

    size = WriteFile(file, buffer, size);
    if(size == -1) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, size);
}

PRIVATE
mrb_value flush(mrb_state *mrb, mrb_value self) {

    if(!FlushFile(DATA_PTR(self))) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value move_to(mrb_state *mrb, mrb_value self) {
    mrb_int offset = 0;
    mrb_int from   = 0;

    IGNORE_RETURN mrb_get_args(mrb, "ii", &offset, &from);

    if(!SeekFile(DATA_PTR(self), offset, from)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value position(mrb_state *mrb, mrb_value self) {
    Sint64 offset = 0;

    offset = TellFile(DATA_PTR(self));
    if(offset == -1) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, offset);
}

PRIVATE
mrb_value read_8(mrb_state *mrb, mrb_value self) {
    Sint8 value = 0;

    if(!ReadFileS8(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value read_16_be(mrb_state *mrb, mrb_value self) {
    Sint16 value = 0;

    if(!ReadFileS16BE(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value read_16_le(mrb_state *mrb, mrb_value self) {
    Sint16 value = 0;

    if(!ReadFileS16LE(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value read_32_be(mrb_state *mrb, mrb_value self) {
    Sint32 value = 0;

    if(!ReadFileS32BE(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value read_32_le(mrb_state *mrb, mrb_value self) {
    Sint32 value = 0;

    if(!ReadFileS32LE(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value read_64_be(mrb_state *mrb, mrb_value self) {
    Sint64 value = 0;

    if(!ReadFileS64BE(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value read_64_le(mrb_state *mrb, mrb_value self) {
    Sint64 value = 0;

    if(!ReadFileS64LE(DATA_PTR(self), &value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_int_value(mrb, value);
}

PRIVATE
mrb_value write_8(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS8(DATA_PTR(self), (Sint8)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value write_16_be(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS16BE(DATA_PTR(self), (Sint16)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value write_16_le(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS16LE(DATA_PTR(self), (Sint16)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value write_32_be(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS32BE(DATA_PTR(self), (Sint32)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value write_32_le(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS32LE(DATA_PTR(self), (Sint32)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value write_64_be(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS64BE(DATA_PTR(self), (Sint64)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PRIVATE
mrb_value write_64_le(mrb_state *mrb, mrb_value self) {
    mrb_int value = 0;

    IGNORE_RETURN mrb_get_args(mrb, "i", &value);

    if(!WriteFileS64LE(DATA_PTR(self), (Sint64)value)) {
        RaiseRuntimeError(mrb);
    }

    return mrb_nil_value();
}

PUBLIC
void DefineFileClass(mrb_state *mrb) {
    struct RClass *file = NULL;

    SAVE_ARENA(mrb, arena_index);

    file = mrb_define_class(mrb, "File", mrb->object_class);

    mrb_define_const(mrb, file, "MODE_READ",    mrb_int_value(mrb, FILE_MODE_READ));
    mrb_define_const(mrb, file, "MODE_WRITE",   mrb_int_value(mrb, FILE_MODE_WRITE));
    mrb_define_const(mrb, file, "MODE_APPEND",  mrb_int_value(mrb, FILE_MODE_APPEND));
    mrb_define_const(mrb, file, "FROM_START",   mrb_int_value(mrb, SDL_IO_SEEK_SET));
    mrb_define_const(mrb, file, "FROM_CURRENT", mrb_int_value(mrb, SDL_IO_SEEK_CUR));
    mrb_define_const(mrb, file, "FROM_END",     mrb_int_value(mrb, SDL_IO_SEEK_END));

    mrb_define_class_method(mrb, file, "archive?",            self_is_archive,          MRB_ARGS_NONE());
    mrb_define_class_method(mrb, file, "set_write_directory", self_set_write_directory, MRB_ARGS_REQ(1));

    mrb_define_method(mrb, file, "initialize",      initialize,      MRB_ARGS_REQ(2));
    mrb_define_method(mrb, file, "initialize_copy", initialize_copy, MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "close",           close,           MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "closed?",         is_closed,       MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "size",            size,            MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read",            read,            MRB_ARGS_OPT(1));
    mrb_define_method(mrb, file, "write",           write,           MRB_ARGS_REQ(1)|MRB_ARGS_OPT(1));
    mrb_define_method(mrb, file, "flush",           flush,           MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "move_to",         move_to,         MRB_ARGS_REQ(2));
    mrb_define_method(mrb, file, "position",        position,        MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_8",          read_8,          MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_16_be",      read_16_be,      MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_16_le",      read_16_le,      MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_32_be",      read_32_be,      MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_32_le",      read_32_le,      MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_64_be",      read_64_be,      MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "read_64_le",      read_64_le,      MRB_ARGS_NONE());
    mrb_define_method(mrb, file, "write_8",         write_8,         MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "write_16_be",     write_16_be,     MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "write_16_le",     write_16_le,     MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "write_32_be",     write_32_be,     MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "write_32_le",     write_32_le,     MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "write_64_be",     write_64_be,     MRB_ARGS_REQ(1));
    mrb_define_method(mrb, file, "write_64_le",     write_64_le,     MRB_ARGS_REQ(1));

    mrb_define_alias(mrb, file, "length", "size");

    IGNORE_RETURN mrb_load_irep(mrb, File_symbol);

    RESTORE_ARENA(mrb, arena_index);
}
