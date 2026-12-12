/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "Clip.h"

#include <Audio/AudioPlayer.h>

namespace Audio {

ErrorOr<OwnedRef<Clip>> Clip::load(AssetMetadata& metadata, Blob data)
{
    auto& player = AudioPlayer::the();

    auto* data_stream = SDL_IOFromConstMem(data.data(), data.size());
    if (!data_stream) {
        return Error { myprintf("Failed to create in-memory SDL_IO for audio clip `{}`: {}"_s,
            {
                metadata.fullName,
                String::from_null_terminated(SDL_GetError()),
            }) };
    }

    // FIXME: Determine if we should predecode audio or not. For now, I'm going with "yes".
    auto* audio = MIX_LoadAudio_IO(&player.mixer(), data_stream, true, true);
    if (!audio) {
        return Error { myprintf("Failed to load audio clip `{}`: {}"_s,
            {
                metadata.fullName,
                String::from_null_terminated(SDL_GetError()),
            }) };
    }

    return adopt_own(*new Clip(audio));
}

Clip::Clip()
    : m_audio(nullptr)
{
}

Clip::Clip(MIX_Audio* audio)
    : m_audio(audio)
{
}

// NB: Clean-up happens in unload() currently.
Clip::~Clip() = default;

void Clip::play() const
{
    // We want some kind of no-op audio clip for use as the default placeholder.
    // Probably that means returning an "empty" wrapper which no-ops for each method.
    if (!m_audio)
        return;

    // FIXME: Implement this properly!
    MIX_PlayAudio(&AudioPlayer::the().mixer(), m_audio);
}

void Clip::unload(AssetMetadata&)
{
    MIX_DestroyAudio(m_audio);
    m_audio = nullptr;
}

}
