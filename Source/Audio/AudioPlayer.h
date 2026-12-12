/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <SDL3_mixer/SDL_mixer.h>
#include <Util/ErrorOr.h>

namespace Audio {

class AudioPlayer {
public:
    static ErrorOr<Empty> initialize();
    static AudioPlayer& the();

    ~AudioPlayer();

    // FIXME: Temporary for hacky playback.
    MIX_Mixer& mixer() { return m_mixer; }

private:
    explicit AudioPlayer(MIX_Mixer&);

    MIX_Mixer& m_mixer;
};

}
