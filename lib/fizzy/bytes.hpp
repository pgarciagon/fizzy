// Fizzy: A fast WebAssembly interpreter
// Copyright 2019-2020 The Fizzy Authors.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <cstdint>
#include <string>

// Suppress char_traits<uint8_t> deprecation warning introduced in libc++ 16+
// (triggered as an error with Clang/Xcode 26+ on macOS).
// std::basic_string<uint8_t> is non-standard but widely used; a proper fix
// would replace bytes/bytes_view with span<uint8_t>, tracked separately.
#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wdeprecated-declarations"
#endif

namespace fizzy
{
using bytes = std::basic_string<uint8_t>;
using bytes_view = std::basic_string_view<uint8_t>;

}  // namespace fizzy

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif
