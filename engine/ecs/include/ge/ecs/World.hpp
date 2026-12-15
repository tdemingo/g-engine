#pragma once 

#include <ge/core/Assert.hpp>
#include <ge/core/Types.hpp>
#include <ge/ecs/Entity.hpp>
#include <ge/ecs/EntityManager.hpp>
#include <ge/ecs/IComponentPool.hpp>
#include <ge/ecs/SparsePool.hpp>
#include <ge/ecs/View.hpp>
#include <ge/ecs/CommandBuffer.hpp>

#include <concepts>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace ge::ecs
{

    class World
    {
    public:
        [[nodiscard]] Entity createEntity();
        bool destroyEntity(Entity e);

        [[nodiscard]] bool isAlive(Entity e) const noexcept;
        [[nodiscard]] u32  aliveCount() const noexcept;

        template <typename T, typename... Args>
        T& add(Entity e, Args&&... args)
        {
            GE_ASSERT(isAlive(e), "Cannot add component to a dead or null entity");
            return getOrCreatePool<T>().emplace(e, std::forward<Args>(args)...);
        }

        template <typename T>
        [[nodiscard]] bool has(Entity e) const noexcept
        {
            if (!isAlive(e))
            {
                return false;
            }
            const auto* pool = findPool<T>();
            return pool != nullptr && pool->has(e);
        }

        template <typename T>
        [[nodiscard]] T& get(Entity e)
        {
            GE_ASSERT(isAlive(e), "Cannot get component from a dead or null entity");
            auto* pool = findPool<T>();
            GE_ASSERT(pool != nullptr, "Component pool does not exist in World");
            [[assume(pool != nullptr)]];
            return pool->get(e);
        }

        template <typename T>
        void remove(Entity e) {
            if (!isAlive(e)) {
                return;
            }
            if (auto* pool = findPool<T>(); pool != nullptr) {
                pool->remove(e);
            }
        }

        template <typename... Ts>
        [[nodiscard]] View<std::remove_cvref_t<Ts>...> view() noexcept
        {
            return View<std::remove_cvref_t<Ts>...>{findPool<Ts>()...};
        }

        template <typename... Ts, typename Func>
        void each(Func&& fn)
        {
            static_assert(sizeof...(Ts) > 0, "World::each requires at least one component type");

            if constexpr (sizeof...(Ts) == 1)
            {
                using First = std::remove_cvref_t<Ts...[0]>;
                auto* pool  = findPool<First>();
                if (pool == nullptr)
                {
                    return;
                }

                const auto& ents  = pool->entities();
                auto&       comps = pool->data();
                for (usize i = 0; i < comps.size(); ++i)
                {
                    invokeEach(fn, ents[i], comps[i]);
                }
            }
            else
            {
                auto runWithPools = [&](auto*... pools)
                {
                    if(((pools == nullptr || pools->size() == 0u) || ...))
                    {
                        return;
                    }

                    const auto*                firstPool     = pools...[0];
                    const std::vector<Entity>* pivotEntities = &firstPool->entities();
                    usize                      minSize       = firstPool->size();

                    auto pickSmallest = [&](const auto* pool)
                    {
                        if (pool->size() < minSize)
                        {
                            minSize       = pool->size();
                            pivotEntities = &pool->entities();
                        }
                    };
                    (pickSmallest(pools), ...);

                    for (const Entity e: *pivotEntities)
                    {
                        if((pools->has(e) && ...))
                        {
                            invokeEach(fn, e, pools->get(e)...);
                        }
                    }
                };

                runWithPools(findPool<Ts>()...);
            }
        }

        void destroyDeferred(Entity e) { m_commands.destroyEntity(e); }

        template <typename Func>
        void defer(Func&& action) { m_commands.defer(std::forward<Func>(action)); }

        void flush() { m_commands.flush(*this); }

    private:
        template <typename T>
        [[nodiscard]] SparsePool<std::remove_cvref_t<T>>& getOrCreatePool()
        {
            using CleanT       = std::remove_cvref_t<T>;
            const usize typeId = ComponentRegistry::id<CleanT>();

            if (typeId >= m_pools.size())
            {
                m_pools.resize(typeId + 1u);
            }
            if (!m_pools[typeId])
            {
                m_pools[typeId] = std::make_unique<SparsePool<CleanT>>();
            }
            return *static_cast<SparsePool<CleanT>*>(m_pools[typeId].get());
        }

        template <typename T>
        [[nodiscard]] SparsePool<std::remove_cvref_t<T>>* findPool() noexcept
        {
            using CleanT       = std::remove_cvref_t<T>;
            const usize typeId = ComponentRegistry::id<CleanT>();

            if (typeId >= m_pools.size() || !m_pools[typeId]) {
                return nullptr;
            }
            return static_cast<SparsePool<CleanT>*>(m_pools[typeId].get());
        }

        template <typename T>
        [[nodiscard]] const SparsePool<std::remove_cvref_t<T>>* findPool() const noexcept
        {
            using CleanT       = std::remove_cvref_t<T>;
            const usize typeId = ComponentRegistry::id<CleanT>();

            if (typeId >= m_pools.size() || !m_pools[typeId]) {
                return nullptr;
            }
            return static_cast<const SparsePool<CleanT>*>(m_pools[typeId].get());
        }

        template <typename Func, typename... Comps>
        static void invokeEach(Func& fn, Entity e, Comps&... comps)
        {
            if constexpr ( std::invocable<Func&, Entity, Comps&...>)
            {
                fn(e, comps...);
            }
            else
            {
                static_assert(std::invocable<Func&, Comps&...>,
                    "Callback must accept (Entity, Ts&...) or (Ts&...)");
                fn(comps...);
            }
        }

        EntityManager                                  m_entities;
        std::vector<std::unique_ptr<IComponentPool>>   m_pools;
        CommandBuffer m_commands;
    };

}