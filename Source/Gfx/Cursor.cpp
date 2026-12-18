/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "Cursor.h"
#include <Assets/AssetManager.h>
#include <Assets/AssetRef.h>
#include <Assets/ContainerAsset.h>
#include <IO/File.h>
#include <SDL3_image/SDL_image.h>
#include <Util/Lexer.h>
#include <Util/LineReader.h>

// FIXME: Put this somewhere proper eventually. It's currently duplicated with the Texture loading code.
static SDL_Surface* createSurfaceFromFileData(Blob fileData, String name)
{
    SDL_Surface* result = nullptr;

    ASSERT(fileData.size() > 0);      //, "Attempted to create a surface from an unloaded asset! ({0})", {name});
    ASSERT(fileData.size() < s32Max); //, "File '{0}' is too big for SDL's RWOps!", {name});

    SDL_IOStream* rw = SDL_IOFromConstMem(fileData.data(), truncate32(fileData.size()));
    if (rw) {
        result = IMG_Load_IO(rw, 0);

        if (result == nullptr) {
            logError("Failed to create SDL_Surface from asset '{0}'!\n{1}"_s, { name, String::from_null_terminated(SDL_GetError()) });
        }

        SDL_CloseIO(rw);
    } else {
        logError("Failed to create SDL_RWops from asset '{0}'!\n{1}"_s, { name, String::from_null_terminated(SDL_GetError()) });
    }

    return result;
}

ErrorOr<OwnedRef<Cursor>> Cursor::load(AssetMetadata& metadata, Blob data)
{
    auto* cursor_surface = createSurfaceFromFileData(data, metadata.shortName);
    V2I hotspot = metadata.metadata.get<V2I>("hotspot"_s).value_or(V2I {});
    auto* sdl_cursor = SDL_CreateColorCursor(cursor_surface, hotspot.x, hotspot.y);
    SDL_DestroySurface(cursor_surface);

    return adopt_own(*new Cursor(sdl_cursor));
}

Cursor::Cursor()
    : m_sdl_cursor(SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT))
{
}

Cursor::Cursor(SDL_Cursor* sdl_cursor)
    : m_sdl_cursor(sdl_cursor)
{
}

void Cursor::set_as_cursor() const
{
    SDL_SetCursor(m_sdl_cursor);
}

void Cursor::unload(AssetMetadata&)
{
    if (m_sdl_cursor != nullptr) {
        SDL_DestroyCursor(m_sdl_cursor);
        m_sdl_cursor = nullptr;
    }
}
