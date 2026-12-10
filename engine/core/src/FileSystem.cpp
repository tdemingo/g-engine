#include <ge/core/FileSystem.hpp>

#include <format>
#include <fstream>

namespace ge::fs
{

    bool exists(const std::filesystem::path& path) noexcept
    {
        std::error_code ec;
        return std::filesystem::exists(path, ec);
    }

    Result<std::string> readText(const std::filesystem::path& path)
    {
        if(!ge::fs::exists(path))
        {
            return std::unexpected(Error{
                ErrorCode::FileNotFound,
                std::format("File not found: '{}'", path.string())
            });
        }

        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if(!file.is_open())
        {
            return std::unexpected(Error{
                ErrorCode::FileReadFailed,
                std::format("Failed to open file: '{}'", path.string())
            });
        }

        const std::streampos endPos = file.tellg();
        if (endPos < 0) 
        {
            return std::unexpected(Error{
                ErrorCode::FileReadFailed,
                std::format("Failed to determine file size: '{}'", path.string())
            });
        }

        const auto size = static_cast<usize>(endPos);
        std::string content(size, '\0');

        file.seekg(0, std::ios::beg);
        if (size > 0 && !file.read(content.data(), static_cast<std::streamsize>(size))) 
        {
            return std::unexpected(Error{
                ErrorCode::FileReadFailed,
                std::format("Failed to read file: '{}'", path.string())
            });
        }

        return content;
    }

    Result<std::vector<std::byte>> readBinary(const std::filesystem::path& path) 
    {
        if (!ge::fs::exists(path)) 
        {
            return std::unexpected(Error{
                ErrorCode::FileNotFound,
                std::format("File not found: '{}'", path.string())
            });
        }

        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file.is_open()) 
        {
            return std::unexpected(Error{
                ErrorCode::FileReadFailed,
                std::format("Failed to open binary file: '{}'", path.string())
            });
        }

        const std::streampos endPos = file.tellg();
        if (endPos < 0) 
        {
            return std::unexpected(Error{
                ErrorCode::FileReadFailed,
                std::format("Failed to determine binary file size: '{}'", path.string())
            });
        }

        const auto size = static_cast<usize>(endPos);
        std::vector<std::byte> buffer(size);

        file.seekg(0, std::ios::beg);
        if (size > 0 && !file.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(size))) 
        {
            return std::unexpected(Error{
                ErrorCode::FileReadFailed,
                std::format("Failed to read binary file: '{}'", path.string())
            });
        }

        return buffer;
    }

    std::string_view embeddedEngineTag() noexcept
    {
        static constexpr char kTagBytes[] = {
            #embed "engine_tag.txt"
        };
        return std::string_view{kTagBytes, sizeof(kTagBytes)};
    }

}