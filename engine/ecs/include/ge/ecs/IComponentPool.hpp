#pragma once

#include <ge/core/Types.hpp>

#include <type_traits>

namespace ge::ecs
{

    class ComponentRegistry
    {
    public:
        template <typename T>
        [[nodiscard]] static usize id() noexcept
        {
            return idForCleanType<std::remove_cvref_t<T>>();
        }

    private:
        template <typename CleanT>
        [[nodiscard]] static usize idForCleanType() noexcept
        {
            static const usize value = s_nextId++;
            return value;
        }

        inline static usize s_nextId = 0;
    };

    class IComponentPool
    {
    public:
        virtual ~IComponentPool() = default;

        virtual void removeIfPresent(u32 entityIndex) = 0;

        [[nodiscard]] virtual usize size() const noexcept = 0;
    };

}