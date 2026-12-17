// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: A header for frequently used identifiers.
#ifndef COMMON_H
#define COMMON_H

#include "Platform.h"
#include <SDL3/SDL.h>
#include <physfs.h>
#include <mruby.h>
#include <mruby/compile.h>
#include <mruby/irep.h>
#include <mruby/value.h>
#include <mruby/data.h>
#include <mruby/variable.h>
#include <mruby/class.h>
#include <mruby/string.h>
#include <mruby/array.h>
#include <mruby/hash.h>

#define PRIVATE         static
#define PUBLIC          extern
#define PLATFORM_INLINE static SDL_INLINE

#endif /*COMMON_H*/
