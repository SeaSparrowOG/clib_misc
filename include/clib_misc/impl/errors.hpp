#pragma once

#include "defines.hpp"

namespace clib_misc::errors {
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

    class ToFormError
    {
    public:
        enum class Code
        {
            EmptyString,
            MalformedString,
            TooManyDelimiters,
            MissingModName,
            NoFormID,
            FormIDOutOfRange,

            PluginNotLoaded,
            FormNotFound,
            WrongFormType,
            TweaksMissing,
            DataHandlerMissing
        };

        ToFormError() = delete;
        constexpr explicit ToFormError(const Code code) noexcept : _code(code) {}

        constexpr ToFormError(const ToFormError&) noexcept = default;
        constexpr ToFormError(ToFormError&&) noexcept = default;
        constexpr ToFormError& operator=(const ToFormError&) noexcept = default;
        constexpr ToFormError& operator=(ToFormError&&) noexcept = default;
        constexpr ~ToFormError() noexcept = default;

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
                case Code::PluginNotLoaded: return "Plugin Not Loaded";
                case Code::FormNotFound: return "Form Not Found";
                case Code::WrongFormType: return "Wrong Form Type";
                case Code::TweaksMissing: return "PO3's Tweaks Missing";
                case Code::DataHandlerMissing: return "Data Handler Missing";
                default: std::unreachable();
            }
        }

        [[nodiscard]]
        constexpr bool IsFatal() const noexcept {
            switch(_code) {
                case Code::PluginNotLoaded:
                case Code::FormNotFound:
                    return false;
            }
            return true;
        }

    private:
        Code _code;
    };
}
