#pragma once

#include <concepts>
#include <cstdio>
#include <format>
#include <print>
#include <source_location>
#include <string_view>
#include <type_traits>
#include <utility>

namespace ge::log 
{

    template <typename... Args>
    struct FormatWithLocation 
    {
        std::format_string<Args...> fmt;
        std::source_location        loc;

        template <typename S>
            requires std::convertible_to<const S&, std::string_view>
        consteval FormatWithLocation(
            const S& s,
            std::source_location l = std::source_location::current())
            : fmt(s), loc(l) {}
    };

    template <typename... Args>
    void info(FormatWithLocation<std::type_identity_t<Args>...> msg, Args&&... args) {
        std::println(stdout, "[INFO]  {}:{} | {}",
            msg.loc.file_name(),
            msg.loc.line(),
            std::format(msg.fmt, std::forward<Args>(args)...));
    }

    template <typename... Args>
    void warn(FormatWithLocation<std::type_identity_t<Args>...> msg, Args&&... args) {
        std::println(stderr, "[WARN]  {}:{} | {}",
            msg.loc.file_name(),
            msg.loc.line(),
            std::format(msg.fmt, std::forward<Args>(args)...));
    }

    template <typename... Args>
    void error(FormatWithLocation<std::type_identity_t<Args>...> msg, Args&&... args) {
        std::println(stderr, "[ERROR] {}:{} | {}",
            msg.loc.file_name(),
            msg.loc.line(),
            std::format(msg.fmt, std::forward<Args>(args)...));
    }

}