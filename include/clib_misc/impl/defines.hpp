#pragma once

#if !__has_include(<RE/Skyrim.h>)
#error "clib_misc requires CommonLibSSE, which the consuming project must provide. Make sure its include directory is available to this target."
#endif

#include <RE/Skyrim.h>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <exception>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>
#include <vector>

namespace clib_misc::templates {
    template <typename T, typename U>
    concept fundamentally_same = std::is_same_v<
        std::remove_cvref_t<T>,
        std::remove_cvref_t<U>
    >;

    template <typename T>
    concept is_integral = !fundamentally_same<T, bool> && std::is_integral_v<T>;

    template <typename T>
    concept is_floating_point = std::is_floating_point_v<T>;

    template <typename T>
    concept is_numeric = is_integral<T> || is_floating_point<T>;

    template <typename T>
    struct from_chars_type { using type = std::remove_cv_t<T>; };

    template <is_integral T>
    struct from_chars_type<T>
    {
        using type = std::conditional_t<
            std::is_signed_v<T>,
            std::make_signed_t<std::remove_cv_t<T>>,
            std::make_unsigned_t<std::remove_cv_t<T>>
        >;
    };
}
