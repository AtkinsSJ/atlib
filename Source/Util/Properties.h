/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <Util/ErrorOr.h>
#include <Util/HashMap.h>
#include <Util/Lexer.h>
#include <Util/String.h>
#include <Util/StringTable.h>
#include <Util/Variant.h>

// Essentially a `HashMap<String, Anything>`.
class Properties {
public:
    using Value = Variant<bool, float, s32, Alignment, Padding, String, V2I>;

    using ValueParser = Function<ErrorOr<Value>(StringView property_name, Lexer& value_lexer)>;
    static ErrorOr<Properties> from_file(String const& filename, Blob file, ValueParser const&);

    template<typename T>
    Optional<T const&> get(String const& name) const
    {
        if (auto value = m_properties.get(name); value.has_value()) {
            if (auto* typed_value = value->try_get<T>())
                return *typed_value;
        }
        return {};
    }

    template<typename T>
    Optional<T const&> get(StringView name) const
    {
        return get<T>(m_property_names.intern(name));
    }

    template<typename T>
    void set(String const& name, T const& value)
    {
        m_properties.set(name, value);
    }

    template<typename T>
    void set(StringView name, T const& value)
    {
        set(m_property_names.intern(name), value);
    }

private:
    mutable StringTable m_property_names;
    HashMap<String, Value> m_properties;
};
