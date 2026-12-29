#pragma once

#include "defines.hpp"

namespace clib_json::errors {
    class ToNumError
    {
    public:
        enum class Code
        {
            EmptyString,
            InvalidString,
            NotANumber,
            OutOfRange
        };

        ToNumError() = delete;
        constexpr explicit ToNumError(const Code code) noexcept : _code(code) {}

        constexpr ToNumError(const ToNumError&) noexcept = default;
        constexpr ToNumError(ToNumError&&) noexcept = default;
        constexpr ToNumError& operator=(const ToNumError&) noexcept = default;
        constexpr ToNumError& operator=(ToNumError&&) noexcept = default;
        constexpr ~ToNumError() noexcept = default;

        [[nodiscard]]
        constexpr const Code Get() const noexcept {
            return _code;
        }

        [[nodiscard]]
        std::string_view ToString() const {
            switch (_code) {
                case Code::EmptyString: return "Empty String";
                case Code::InvalidString: return "Invalid String";
                case Code::NotANumber: return "Not A Number";
                case Code::OutOfRange: return "Result Out of Range";
                default: std::unreachable();
            }
        }

        [[nodiscard]]
        constexpr bool IsFatal() const noexcept {
            return true;
        }

    private:
        Code _code;
    };

    class ToParsedStringError
    {
    public:
        enum class Code
        {
            EmptyString,
            MalformedString,
            TooManyDelimiters,
            MissingModName,
            NoFormID,
            FormIDOutOfRange
        };

        ToParsedStringError() = delete;
        constexpr explicit ToParsedStringError(const Code code) noexcept : _code(code) {}

        constexpr ToParsedStringError(const ToParsedStringError&) noexcept = default;
        constexpr ToParsedStringError(ToParsedStringError&&) noexcept = default;
        constexpr ToParsedStringError& operator=(const ToParsedStringError&) noexcept = default;
        constexpr ToParsedStringError& operator=(ToParsedStringError&&) noexcept = default;
        constexpr ~ToParsedStringError() noexcept = default;

        [[nodiscard]]
        constexpr const Code Get() const noexcept {
            return _code;
        }

        [[nodiscard]]
        std::string_view ToString() const {
            switch (_code) {
                case Code::EmptyString: return "Empty String";
                case Code::MalformedString: return "Malformed String";
                case Code::TooManyDelimiters: return "Too Many Delimiters";
                case Code::MissingModName: return "Missing Mod Name";
                case Code::NoFormID: return "No FormID";
                case Code::FormIDOutOfRange: return "FormID Out of Range";
                default: std::unreachable();
            }
        }

        [[nodiscard]]
        constexpr bool IsFatal() const noexcept {
            return true;
        }

    private:
        Code _code;
    };
}
