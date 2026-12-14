#pragma once

#include <ge/ecs/Entity.hpp>
#include <ge/ecs/World.hpp>

#include <functional>
#include <utility>
#include <vector>

namespace ge::ecs
{

    class CommandBuffer
    {
    public:
        void destroyEntity(Entity e)
        {
            m_toDestroy.push_back(e);
        }

        template <typename Func>
        void defer(Func&& action)
        {
            m_actions.emplace_back(std::forward<Func>(action));
        }

        void flush(World& world)
        {
            for (auto& action : m_actions)
            {
                action(world);
            }
            m_actions.clear();
            
            for (const Entity e: m_toDestroy)
            {
                world.destroyEntity(e);
            }
            m_toDestroy.clear();
        }

        [[nodiscard]] bool empty() const noexcept
        {
            return m_toDestroy.empty() && m_actions.empty();
        }

    private:
        std::vector<Entity> m_toDestroy;
        std::vector<std::move_only_function<void(World&)>> m_actions;
    };

}