/*
 * Copyright (c) 2025, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <SDL3/SDL_platform_defines.h>

#ifdef SDL_PLATFORM_LINUX
#    define OS_LINUX 1
#else
#    define OS_LINUX 0
#endif

#ifdef SDL_PLATFORM_WINDOWS
#    define OS_WINDOWS 1
#else
#    define OS_WINDOWS 0
#endif

class StringView;
void open_url_unsafe(StringView url);
