#pragma once

#include <ge/core/Log.hpp>

#include <cstdlib>

#if __has_include(<debugging>)
    #include <debugging>
    #define GE_DEBUG_BREAK() std::breakpoint_if_debugging()
#elif defined(_MSC_VER)
    #define GE_DEBUG_BREAK() __debugbreak()
#else
    #define GE_DEBUG_BREAK() __builtin_trap()
#endif

namespace ge::detail 
{

    [[noreturn]] inline void failAssert(const char* expr) {
        ge::log::error("Assertion failed: ({})", expr);
        GE_DEBUG_BREAK();
        std::abort();
    }

}

#ifndef NDEBUG
    #define GE_ASSERT(cond, ...)                                               \
        do {                                                                   \
            if (!(cond)) {                                                     \
                ge::log::error("Assertion failed: ({}) -> " __VA_ARGS__, #cond); \
                GE_DEBUG_BREAK();                                              \
                std::abort();                                                  \
            }                                                                  \
        } while (false)
#else
    #define GE_ASSERT(cond, ...) do { (void)sizeof(cond); } while (false)
#endif

#define GE_VERIFY(cond, ...)                                                   \
    do {                                                                       \
        if (!(cond)) {                                                         \
            ge::log::error("Verification failed: ({}) -> " __VA_ARGS__, #cond); \
            GE_DEBUG_BREAK();                                                  \
            std::abort();                                                      \
        }                                                                      \
    } while (false)
