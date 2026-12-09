/*
 * Copyright (c) 2025-2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "Paths.h"
#include <SDL3/SDL_filesystem.h>

namespace Paths {

static Optional<String> s_org_name;
static Optional<String> s_app_name;

void set_app_paths(String org_name, String app_name)
{
    ASSERT(!s_org_name.has_value());
    ASSERT(!s_app_name.has_value());

    s_org_name = move(org_name);
    s_app_name = move(app_name);
}

String user_data()
{
    return String::from_null_terminated(SDL_GetPrefPath(
        s_org_name.value().raw_pointer_to_characters(),
        s_app_name.value().raw_pointer_to_characters()));
}

String user_settings_file()
{
    static String settings_file_name = "settings.cnf"_s;
    return myprintf("{0}{1}"_s, { user_data(), settings_file_name }, true);
}

}
