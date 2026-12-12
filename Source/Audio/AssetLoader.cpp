/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "AssetLoader.h"

#include <Audio/Clip.h>

namespace Audio {

void AssetLoader::register_types(AssetManager& assets)
{
    Clip::set_asset_type(assets.register_asset_type("AudioClip"_s, *this, { .directory = "audio"_sv }));
}

void AssetLoader::create_placeholder_assets(AssetManager& assets)
{
    assets.set_placeholder_asset(Clip::asset_type(), adopt_own(*new Clip));
}

Optional<String> AssetLoader::make_asset_path(AssetManager const& assets, AssetType type, StringView short_name)
{
    if (type == Clip::asset_type())
        return myprintf("{0}/audio/{1}"_s, { assets.assetsPath, short_name }, true);
    return {};
}

ErrorOr<OwnedRef<Asset>> AssetLoader::load_asset(AssetMetadata& metadata, Blob file_data)
{
    if (metadata.type == Clip::asset_type()) {
        auto clip_or_error = Clip::load(metadata, file_data);
        if (clip_or_error.is_error())
            return clip_or_error.release_error();
        return { clip_or_error.release_value() };
    }

    VERIFY_NOT_REACHED();
}

}
