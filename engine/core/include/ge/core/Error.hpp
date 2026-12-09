#pragma once

#include <ge/core/Types.hpp>

#include <expected>
#include <string>

namespace ge 
{

    enum class ErrorCode : u8 
    {
        FileNotFound,
        FileReadFailed,
        InvalidFormat,
        ShaderCompileFailed,
        ShaderLinkFailed,
        BackendInitFailed,
        OutOfCapacity,
        InvalidHandle
    };

    struct Error {
        ErrorCode   code;
        std::string message;
    };

    template <typename T>
    using Result = std::expected<T, Error>;

}