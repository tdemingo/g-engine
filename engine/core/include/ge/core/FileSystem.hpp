#pragma once

#include <ge/core/Error.hpp>

#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace ge::fs
{

    [[nodiscard]] bool exists(const std::filesystem::path& path) noexcept;

    [[nodiscard]] Result<std::string> readText(const std::filesystem::path& path);

    [[nodiscard]] Result<std::vector<std::byte>> readBinary(const std::filesystem::path& path);

    [[nodiscard]] std::string_view embeddedEngineTag() noexcept;

}
