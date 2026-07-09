// Fizzy: A fast WebAssembly interpreter
// Copyright 2019-2020 The Fizzy Authors.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

namespace fizzy
{
// bytes/bytes_view are byte strings. They were historically defined as
// std::basic_string<uint8_t> / std::basic_string_view<uint8_t>, which rely on
// std::char_traits<unsigned char>. That specialization is non-standard: libc++
// deprecated it in libc++ 16 and its runtime behaviour changed in libc++ 26,
// corrupting byte strings (and any object that owns one) on recent Apple SDKs.
//
// Provide a complete, self-contained character-traits implementation for
// uint8_t so the byte-string types keep their full std::basic_string API
// without depending on std::char_traits<unsigned char> at all.
struct byte_traits
{
    using char_type = uint8_t;
    using int_type = int;
    using off_type = std::streamoff;
    using pos_type = std::streampos;
    using state_type = std::mbstate_t;

    static constexpr void assign(char_type& c1, const char_type& c2) noexcept { c1 = c2; }

    static char_type* assign(char_type* p, std::size_t n, char_type c) noexcept
    {
        if (n != 0)
            std::memset(p, c, n);
        return p;
    }

    static constexpr bool eq(char_type c1, char_type c2) noexcept { return c1 == c2; }

    static constexpr bool lt(char_type c1, char_type c2) noexcept { return c1 < c2; }

    static int compare(const char_type* s1, const char_type* s2, std::size_t n) noexcept
    {
        return n == 0 ? 0 : std::memcmp(s1, s2, n);
    }

    static std::size_t length(const char_type* s) noexcept
    {
        std::size_t n = 0;
        while (s[n] != char_type{0})
            ++n;
        return n;
    }

    static const char_type* find(const char_type* s, std::size_t n, const char_type& c) noexcept
    {
        return n == 0 ? nullptr : static_cast<const char_type*>(std::memchr(s, c, n));
    }

    static char_type* move(char_type* dest, const char_type* src, std::size_t n) noexcept
    {
        if (n != 0)
            std::memmove(dest, src, n);
        return dest;
    }

    static char_type* copy(char_type* dest, const char_type* src, std::size_t n) noexcept
    {
        if (n != 0)
            std::memcpy(dest, src, n);
        return dest;
    }

    static constexpr char_type to_char_type(int_type i) noexcept
    {
        return static_cast<char_type>(i);
    }

    static constexpr int_type to_int_type(char_type c) noexcept { return static_cast<int_type>(c); }

    static constexpr bool eq_int_type(int_type i1, int_type i2) noexcept { return i1 == i2; }

    static constexpr int_type eof() noexcept { return static_cast<int_type>(-1); }

    static constexpr int_type not_eof(int_type i) noexcept
    {
        return eq_int_type(i, eof()) ? static_cast<int_type>(0) : i;
    }
};

using bytes = std::basic_string<uint8_t, byte_traits>;
using bytes_view = std::basic_string_view<uint8_t, byte_traits>;

}  // namespace fizzy
