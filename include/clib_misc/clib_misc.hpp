#pragma once

#include "impl/defines.hpp"
#include "impl/errors.hpp"

namespace clib_misc::string {
    /// @brief Alternative to std::tolower. It is constexpr, but not local friendly.
    /// @param chr The character to lower.
    /// @return If from A to Z, returns the lowercase character, otherwise returns the input.
    [[nodiscard]]
    constexpr char ascii_chr_to_lower(const char chr) noexcept {
        constexpr char diff = 'a' - 'A';
        if (chr >= 'A' && chr <= 'Z') {
            return static_cast<char>(chr + diff);
        }
        return chr;
    }

    /// @brief Alternative to std::iswhitespace. It is constexpr, but not locale friendly.
    /// @param chr Character to test
    /// @return true if it is a whitespace, false otherwise.
    [[nodiscard]]
    constexpr bool is_whitespace(const char chr) noexcept {
        return chr == ' ' || (chr >= '\t' && chr <= '\r');
    }

    /// @brief Trims trailing and leading whitespace. It is constexpr.
    /// @param str The string to trim.
    /// @param begin Where to begin trimming from. Default is 0, the start of the string.
    /// @param end Where to end trimming. Default is max string size.
    /// @return A view to the trimmed portion of the input.
    [[nodiscard]]
    constexpr std::string_view trim_whitespace(
        const std::string_view str,
        size_t begin = 0u,
        size_t end = std::string_view::npos) noexcept
    {
        end = std::min(end, str.size());
        begin = std::min(begin, end);

        while (begin < end && is_whitespace(str[begin])) {
            ++begin;
        }
        while (end > begin && is_whitespace(str[end - 1u])) {
            --end;
        }
        return str.substr(begin, end - begin);
    }

    /// @brief Tests two input strings to see if they are equal. Characters are converted to lowercase if from `A` to `Z` for the comparisson.
    /// @param lhs String 1.
    /// @param rhs String 2.
    /// @return true if equal, false otherwise.
    [[nodiscard]]
    constexpr bool ascii_str_lowercase_equal(const std::string_view lhs, const std::string_view rhs) noexcept {
        return std::ranges::equal(lhs, rhs, [](const auto lChr, const auto rChr) {
            return lChr == rChr || ascii_chr_to_lower(lChr) == ascii_chr_to_lower(rChr);
        });
    }

    /// @brief Checks if the given string has an extension, case insensitive.
    /// @param str The string.
    /// @param ext The extension.
    /// @param delimiter The delimiter (usually .)
    /// @return true if the string has the extension, false otherwise.
    [[nodiscard]]
    constexpr bool has_extension(const std::string_view str, 
        const std::string_view ext, 
        const char delimiter = '.') noexcept 
    {
        const auto pos = str.rfind(delimiter);
        if (pos == std::string_view::npos) {
            return false;
        }

        const auto extSize = ext.size();
        if (extSize >= str.size() - pos) {
            return false;
        }

        return ascii_str_lowercase_equal(str.substr(pos + 1u), ext);
    }

    /// @brief Checks if the given string is a plugin's file name (.esm, .esl, or .esp), case insensitive.
    /// @param str The string.
    /// @return true if the string is a plugin name, false otherwise.
    [[nodiscard]]
    constexpr bool is_mod_name(const std::string_view str) noexcept {
        return has_extension(str, "esm") ||
            has_extension(str, "esl") ||
            has_extension(str, "esp");
    }

    enum class base
    {
        dec,
        hex,

        generic
    };

    /// @brief Non-throwing alternative to ClibUtil's `to_num` function.
    /// @tparam T The type of number.
    /// @tparam BASE Base 16 or 10. Note that only integrals can be base 16, enforced at compile time.
    /// @param str The string to parse.
    /// @return The number if successful, an error otherwise.
    template <typename T, base BASE = base::generic>
        requires templates::is_numeric<T> && (BASE != base::hex || templates::is_integral<T>)
    [[nodiscard]]
    constexpr std::expected<T, errors::ToNumError> to_num(std::string_view str) noexcept {
        using errors::ToNumError;
        using Code = ToNumError::Code;

        str = trim_whitespace(str);
        if (str.empty()) {
            return std::unexpected(ToNumError(Code::EmptyString));
        }

        typename templates::from_chars_type<T>::type res{};
        std::from_chars_result parsed{};

        if constexpr (templates::is_integral<T>) {
            int radix = BASE == base::hex ? 16 : 10;

            if constexpr (BASE != base::dec) {
                const bool hasPrefix = str.starts_with("0x") || str.starts_with("0X");
                if (hasPrefix) {
                    str.remove_prefix(2u);
                    if (str.empty()) {
                        return std::unexpected(ToNumError(Code::InvalidString));
                    }
                    if (str.front() == '-') {
                        return std::unexpected(ToNumError(Code::NotANumber));
                    }
                }

                if constexpr (BASE == base::generic) {
                    const bool isHex = hasPrefix || std::ranges::any_of(str, [](const char chr) {
                        return (chr >= 'a' && chr <= 'f') || (chr >= 'A' && chr <= 'F');
                    });
                    if (isHex) {
                        radix = 16;
                    }
                }
            }

            parsed = std::from_chars(str.data(), str.data() + str.size(), res, radix);
        }
        else {
            parsed = std::from_chars(str.data(), str.data() + str.size(), res, std::chars_format::general);
        }

        if (parsed.ec == std::errc::invalid_argument || parsed.ptr != str.data() + str.size()) {
            return std::unexpected(ToNumError(Code::NotANumber));
        }
        if (parsed.ec == std::errc::result_out_of_range) {
            return std::unexpected(ToNumError(Code::OutOfRange));
        }

        if constexpr (templates::is_floating_point<T>) {
            if (!std::isfinite(res)) {
                return std::unexpected(ToNumError(Code::NotANumber));
            }
        }

        return static_cast<T>(res);
    }

    struct ParsedString
    {
        RE::FormID    _id{};
        std::string   _mod{};
        std::string   _edid{};
    };

    /// @brief Parses a string that is meant to represent a game form.
    /// @param str The string to parse.
    /// @return The components (either FormID + modname and empty EditorID, or just EditorID)
    [[nodiscard]]
    constexpr std::expected<ParsedString, errors::ToParsedStringError> get_parsed_string(const std::string_view str) {
        using errors::ToParsedStringError;
        using Code = ToParsedStringError::Code;

        ParsedString res{};
        const auto delimiter = str.find('|');
        if (delimiter == std::string_view::npos) {
            res._edid = trim_whitespace(str);
            if (res._edid.empty()) {
                return std::unexpected(ToParsedStringError(Code::EmptyString));
            }
            return res;
        }

        const auto first = trim_whitespace(str, 0u, delimiter);
        const auto second = trim_whitespace(str, delimiter + 1u);
        if (second.contains('|')) {
            return std::unexpected(ToParsedStringError(Code::TooManyDelimiters));
        }
        if (first.empty() || second.empty()) {
            return std::unexpected(ToParsedStringError(Code::MalformedString));
        }

        const bool modFirst = is_mod_name(first);
        if (!modFirst && !is_mod_name(second)) {
            return std::unexpected(ToParsedStringError(Code::MissingModName));
        }

        constexpr std::uint32_t maxFormID = 0xFFFFFFu;
        const auto id = to_num<std::uint32_t, base::hex>(modFirst ? second : first);
        if (!id && id.error().Get() != errors::ToNumError::Code::OutOfRange) {
            return std::unexpected(ToParsedStringError(Code::NoFormID));
        }
        if (!id || *id > maxFormID) {
            return std::unexpected(ToParsedStringError(Code::FormIDOutOfRange));
        }

        res._id = *id;
        res._mod = modFirst ? first : second;
        return res;
    }
}