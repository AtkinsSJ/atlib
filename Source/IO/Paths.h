/*
 * Copyright (c) 2025-2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <Util/String.h>

namespace Paths {

void set_app_paths(String org_name, String app_name);

String user_data();
String user_settings_file();

}
