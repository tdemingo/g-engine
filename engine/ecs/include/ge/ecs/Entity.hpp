#pragma once

#include <ge/core/Types.hpp>

namespace ge::ecs
{
    class EntityManager;

    class Entity
    {
    public:
        static constexpr u32 kIndexBits   = 20u;
        static constexpr u32 kGenBits     = 12u;
        static constexpr u32 kIndexMask   = (1u << kIndexBits) - 1u;
        static constexpr u32 kGenMask     = (1u << kGenBits) - 1u;
        static constexpr u32 kInvalidRaw  = 0xFFFFFFFFu;
        static constexpr u32 kMaxEntities = kIndexMask;

        constexpr Entity() noexcept = default;

        [[nodiscard]] constexpr bool isNull() const noexcept { return m_raw == kInvalidRaw; }
        [[nodiscard]] constexpr u32  index() const noexcept { return m_raw & kIndexMask; }
        [[nodiscard]] constexpr u32  generation() const noexcept { return (m_raw >> kIndexBits) & kGenMask; }
        [[nodiscard]] constexpr u32  raw() const noexcept { return m_raw; }

        constexpr bool operator==(const Entity&) const noexcept = default;

    private:
        constexpr explicit Entity(u32 idx, u32 gen) noexcept
            : m_raw(((gen & kGenMask) << kIndexBits) | (idx & kIndexMask)) {}

        friend class EntityManager;

        u32 m_raw = kInvalidRaw;

    };
}