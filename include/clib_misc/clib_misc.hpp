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

namespace clib_misc::forms {
    /// @brief Checks if forms of the given type keep their EditorID at runtime without PO3's Tweaks.
    /// The game only registers a form for lookup by EditorID if the form can return its own, so this covers both.
    /// @param type The form type. For a form class T, this is T::FORMTYPE.
    /// @return true if the EditorID is natively available, false if PO3's Tweaks is required.
    [[nodiscard]]
    constexpr bool supports_edid_without_tweaks(const RE::FormType type) noexcept {
        switch (type) {
            case RE::FormType::Keyword:
            case RE::FormType::LocationRefType:
            case RE::FormType::Action:
            case RE::FormType::Global:
            case RE::FormType::HeadPart:
            case RE::FormType::Race:
            case RE::FormType::Cell:
            case RE::FormType::WorldSpace:
            case RE::FormType::Dialogue:
            case RE::FormType::Quest:
            case RE::FormType::Idle:
            case RE::FormType::AnimatedObject:
            case RE::FormType::ImageAdapter:
            case RE::FormType::VoiceType:
            case RE::FormType::MusicType:
                return true;
            default:
                return false;
        }
    }

    /// @brief Retrieves a form from its EditorID.
    /// @tparam T The type of the form.
    /// @param edid The EditorID.
    /// @return The form (never null) if successful, an error otherwise.
    template <typename T>
    [[nodiscard]]
    std::expected<T*, errors::ToFormError> form_from_edid(const std::string_view edid) noexcept {
        using errors::ToFormError;
        using Code = ToFormError::Code;

        if constexpr (!supports_edid_without_tweaks(T::FORMTYPE)) {
            static auto* tweaks = REX::W32::GetModuleHandleW(L"po3_Tweaks.dll");
            if (!tweaks) {
                return std::unexpected(ToFormError(Code::TweaksMissing));
            }
        }

        auto* form = RE::TESForm::LookupByEditorID(edid);
        if (!form) {
            return std::unexpected(ToFormError(Code::FormNotFound));
        }

        auto* cast = skyrim_cast<T*>(form);
        if (!cast) {
            return std::unexpected(ToFormError(Code::WrongFormType));
        }
        return cast;
    }

    /// @brief Retrieves a form from its plugin and local FormID.
    /// @tparam T The type of the form.
    /// @param mod The plugin's file name, case insensitive.
    /// @param id The local FormID, without the load order index. Up to 0xFFF for light plugins, 0xFFFFFF otherwise.
    /// @return The form (never null) if successful, an error otherwise.
    template <typename T>
    [[nodiscard]]
    std::expected<T*, errors::ToFormError> form_from_mod_and_id(const std::string_view mod, const RE::FormID id) noexcept {
        using errors::ToFormError;
        using Code = ToFormError::Code;

        auto* dataHandler = RE::TESDataHandler::GetSingleton();
        if (!dataHandler) {
            return std::unexpected(ToFormError(Code::DataHandlerMissing));
        }

        const auto* file = dataHandler->LookupModByName(mod);
        if (!file) {
            return std::unexpected(ToFormError(Code::PluginNotLoaded));
        }

        if (id > (file->compileIndex == 0xFE ? 0xFFFu : 0xFFFFFFu)) {
            return std::unexpected(ToFormError(Code::FormIDOutOfRange));
        }

        auto* form = dataHandler->LookupForm(id, mod);
        if (!form) {
            return std::unexpected(ToFormError(Code::FormNotFound));
        }

        auto* cast = skyrim_cast<T*>(form);
        if (!cast) {
            return std::unexpected(ToFormError(Code::WrongFormType));
        }
        return cast;
    }

    /// @brief Retrieves the form that a parsed string represents.
    /// @tparam T The type of the form.
    /// @param parsed The parsed string, see string::get_parsed_string.
    /// @return The form (never null) if successful, an error otherwise.
    template <typename T>
    [[nodiscard]]
    std::expected<T*, errors::ToFormError> form_from_parsed_string(const string::ParsedString& parsed) noexcept {
        if (!parsed._edid.empty()) {
            return form_from_edid<T>(parsed._edid);
        }
        return form_from_mod_and_id<T>(parsed._mod, parsed._id);
    }

    /// @brief Retrieves the form that a string represents.
    /// @tparam T The type of the form.
    /// @param str The string: an EditorID, or a plugin and local FormID separated by `|`, in either order.
    /// @return The form (never null) if successful, an error otherwise.
    template <typename T>
    [[nodiscard]]
    std::expected<T*, errors::ToFormError> form_from_string(const std::string_view str) noexcept {
        using errors::ToFormError;
        using Code = ToFormError::Code;
        using ParseCode = errors::ToParsedStringError::Code;

        const auto parsed = string::get_parsed_string(str);
        if (!parsed) {
            switch (parsed.error().Get()) {
                case ParseCode::EmptyString: return std::unexpected(ToFormError(Code::EmptyString));
                case ParseCode::MalformedString: return std::unexpected(ToFormError(Code::MalformedString));
                case ParseCode::TooManyDelimiters: return std::unexpected(ToFormError(Code::TooManyDelimiters));
                case ParseCode::MissingModName: return std::unexpected(ToFormError(Code::MissingModName));
                case ParseCode::NoFormID: return std::unexpected(ToFormError(Code::NoFormID));
                case ParseCode::FormIDOutOfRange: return std::unexpected(ToFormError(Code::FormIDOutOfRange));
                default: std::unreachable();
            }
        }
        return form_from_parsed_string<T>(*parsed);
    }

    /// @brief Describes a form for printing, as `Plugin.esp|0x800 (KYWD) - Name`.
    /// The name is the EditorID if available, otherwise the display name. If both are empty, only `Plugin.esp|0x800` is returned.
    /// Forms created at runtime use `Temporary Form` as their plugin.
    /// @param form The form. May be null.
    /// @return The description, or `NONE` if the form is null.
    [[nodiscard]]
    inline std::string pretty_print(const RE::TESForm* form) {
        if (!form) {
            return "NONE";
        }

        constexpr auto getSource = [](const RE::TESForm* a_form) -> std::string {
            const auto id = a_form->GetFormID();
            if ((id & 0xFF000000u) == 0xFF000000u) {
                return std::format("Temporary Form|0x{:X}", id & 0xFFFFFFu);
            }

            const auto* file = a_form->GetFile(0);
            if (!file) {
                return std::format("Runtime Form|0x{:08X}", id);
            }
            return std::format("{}|0x{:X}", std::string_view(file->fileName), id & (file->IsLight() ? 0xFFFu : 0xFFFFFFu));
        };

        constexpr auto getName = [](const RE::TESForm* a_form) -> std::string_view {
            const char* name = nullptr;
            if (supports_edid_without_tweaks(a_form->GetFormType())) {
                name = a_form->GetFormEditorID();
            }
            else if (static auto* tweaks = REX::W32::GetModuleHandleW(L"po3_Tweaks.dll"); tweaks) {
                static const auto func = reinterpret_cast<const char* (*)(std::uint32_t)>(
                    REX::W32::GetProcAddress(tweaks, "GetFormEditorID"));
                name = func ? func(a_form->GetFormID()) : nullptr;
            }

            if (!name || !*name) {
                name = a_form->GetName();
            }
            return name ? name : "";
        };

        const auto source = getSource(form);
        const auto name = getName(form);
        if (name.empty()) {
            return std::format("{} ({})", source, RE::FormTypeToString(form->GetFormType()));
        }
        return std::format("{} ({}) - {}", source, RE::FormTypeToString(form->GetFormType()), name);
    }
}
