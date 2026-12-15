#include <ge/ecs/World.hpp>

namespace ge::ecs
{

    Entity World::createEntity()
    {
        return m_entities.create();
    }

    bool World::destroyEntity(Entity e)
    {
        if (!m_entities.destroy(e))
        {
            return false;
        }

        const u32 idx = e.index();
        for (auto& pool : m_pools)
        {
            if (pool)
            {
                pool->removeIfPresent(idx);
            }
        }
        return true;
    }

    bool World::isAlive(Entity e) const noexcept
    {
        return m_entities.isAlive(e);
    }

    u32 World::aliveCount() const noexcept
    {
        return m_entities.aliveCount();
    }

    void CommandBuffer::flush(World& world)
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

}