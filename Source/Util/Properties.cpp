/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "Properties.h"

#include <Debug/Debug.h>
#include <Util/LineReader.h>

ErrorOr<Properties> Properties::from_file(String const& filename, Blob const file, ValueParser const& parse_value)
{
    DEBUG_FUNCTION();

    LineReader reader { filename, file };
    Properties properties;

    while (reader.load_next_line()) {
        Lexer lexer { reader.current_line() };

        auto maybe_property = lexer.consume_token();
        if (!maybe_property.has_value())
            continue;
        auto property_name = maybe_property.release_value();
        lexer.discard_whitespace();

        auto maybe_value = parse_value(property_name, lexer);
        if (maybe_value.is_error())
            return reader.make_error_message("{}"_s, { maybe_value.release_error() });

        properties.set(property_name, maybe_value.release_value());
    }

    return properties;
}
