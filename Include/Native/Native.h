// MIT LICENSE - Copyright (c) Ralph Desir 2025
// Description: Native API Master Header.

#ifndef NATIVE_H
#define NATIVE_H

#include "Common.h"
#include "Static.h"
#include "Mrb.h"
#include "Memory.h"
#include "Error.h"
#include "File.h"
#include "Environment.h"

// Semantic versioning:
// For more information please visit: https://semver.org/
// Don't forget to update the :constant_values? test at: Tests/General/Kernel.rb after changing the version!
// After words run the test to make sure it works: rake "test[general]".
#define PLATFORM_MAJOR_VERSION "0"
#define PLATFORM_MINOR_VERSION "1"
#define PLATFORM_PATCH_VERSION "0"
#define PLATFORM_RELEASE_TYPE  ""
#define PLATFORM_COPYRIGHT     "MIT LICENSE - Copyright (c) 2026 Ralph Desir"

#endif /*NATIVE_H*/
