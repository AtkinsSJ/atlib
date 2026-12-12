/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <Assets/Asset.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace Audio {

class Clip final : public Assets::Asset {
    ASSET_SUBCLASS_METHODS(Clip);

public:
    Clip();
    static ErrorOr<OwnedRef<Clip>> load(AssetMetadata&, Blob data);
    virtual ~Clip() override;

    // FIXME: This should take some args to control playback, and return a nice wrapper for the playing instance.
    void play() const;

    void unload(AssetMetadata& metadata) override;

private:
    explicit Clip(MIX_Audio*);

    MIX_Audio* m_audio;
};

}
