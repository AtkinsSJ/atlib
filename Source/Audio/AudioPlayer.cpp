/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "AudioPlayer.h"

#include <Util/Assert.h>
#include <Util/Log.h>
#include <Util/String.h>

namespace Audio {

static AudioPlayer* s_audio_player = nullptr;

ErrorOr<Empty> AudioPlayer::initialize()
{
    auto* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (!mixer) {
        return Error { myprintf("Failed to create mixer device for AudioPlayer: {0}"_s, { String::from_null_terminated(SDL_GetError()) }) };
    }

    s_audio_player = new AudioPlayer(*mixer);
    return Empty {};
}

AudioPlayer& AudioPlayer::the()
{
    ASSERT(s_audio_player);
    return *s_audio_player;
}

AudioPlayer::~AudioPlayer()
{
    MIX_DestroyMixer(&m_mixer);
}

AudioPlayer::AudioPlayer(MIX_Mixer& mixer)
    : m_mixer(mixer)
{
}

}
