#pragma once

#include <ge/core/Types.hpp>
#include <ge/ecs/Entity.hpp>
#include <ge/ecs/SparsePool.hpp>

#include <tuple>
#include <utility>
#include <vector>

namespace ge::ecs
{

template <typename... Ts>
class View
{
    static_assert(sizeof...(Ts) > 0, "View requires at leat one component type");

public:
    using PoolTuple = std::tuple<SparsePool<Ts>*...>;

    class Iterator
    {
    public:
        Iterator(const std::vector<Entity>* pivot,
                 usize                      count,
                 usize                      index,
                 PoolTuple                  pools) noexcept
            : m_pivot(pivot)
            , m_count(count)
            , m_index(index)
            , m_pools(pools) { skipInvalid(); }

        Iterator& operator++() noexcept
        {
            ++m_index;
            skipInvalid();
            return *this;
        }

        [[nodiscard]] bool operator!=(const Iterator& other) const noexcept
        {
            return m_index != other.m_index;
        }

        [[nodiscard]] std::tuple<Entity, Ts&...> operator*() const
        {
            [[assume(m_pivot != nullptr)]];
            const Entity e = (*m_pivot)[m_index];
            return derefImpl(e, std::index_sequence_for<Ts...>{});
        }

    private:
        void skipInvalid() noexcept
        {
            if constexpr (sizeof...(Ts) > 1)
            {
                while (m_index < m_count)
                {
                    [[assume(m_pivot != nullptr)]];
                    const Entity e = (*m_pivot)[m_index];
                    if (matchesAll(e, std::index_sequence_for<Ts...>{}))
                    {
                        break;
                    }
                    ++m_index;
                }
            }
        }

        template <usize... Is>
        [[nodiscard]] bool matchesAll(Entity e, std::index_sequence<Is...>) const noexcept
        {
            return (hasChecked(std::get<Is>(m_pools), e) && ...);
        }

        template <usize... Is>
        [[nodiscard]] std::tuple<Entity, Ts&...> derefImpl(
            Entity e, std::index_sequence<Is...>) const
        {
            return std::tuple<Entity, Ts&...>{e, getChecked(std::get<Is>(m_pools), e)...};
        }

        template <typename Pool>
        [[nodiscard]] static bool hasChecked(const Pool* pool, Entity e) noexcept
        {
            [[assume(pool != nullptr)]];
            return pool->has(e);
        }

        template <typename Pool>
        [[nodiscard]] static auto& getChecked(Pool* pool, Entity e)
        {
            [[assume(pool != nullptr)]];
            return pool->get(e);
        }

        const std::vector<Entity>* m_pivot = nullptr;
        usize                      m_count = 0u;
        usize                      m_index = 0u;
        PoolTuple                  m_pools{};
    };

    explicit View(SparsePool<Ts>*... pools) noexcept
        : m_pools{pools...}
    {
        if(((pools == nullptr || pools->size() == 0u) || ...))
        {
            return;
        }

        const auto* firstPool = pools...[0];
        m_pivot               = &firstPool->entities();
        m_count               = firstPool->size();

        auto pickSmallest = [&](const auto* pool)
        {
            if(pool->size() < m_count)
            {
                m_count = pool->size();
                m_pivot = &pool->entities();
            }
        };
        (pickSmallest(pools), ...);
    }

    [[nodiscard]] Iterator begin() const noexcept
    {
        return Iterator{m_pivot, m_count, 0u, m_pools};
    }

    [[nodiscard]] Iterator end() const noexcept
    {
        return Iterator{m_pivot, m_count, m_count, m_pools};
    }

private:
    const std::vector<Entity>* m_pivot = nullptr;
    usize                      m_count = 0u;
    PoolTuple                  m_pools{}; 
};

}