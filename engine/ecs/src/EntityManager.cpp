#include <ge/ecs/EntityManager.hpp>

#include <ge/core/Assert.hpp>

namespace ge::ecs
{

    Entity EntityManager::create() 
    {
        u32 idx = 0u;

        if(!m_freeIndices.empty())
        {
            idx = m_freeIndices.back();
            m_freeIndices.pop_back();
        }
        else
        {
            GE_ASSERT(m_generations.size() < Entity::kMaxEntities,
                "EntityManager reached maximun entity capacity");
            idx = static_cast<u32>(m_generations.size());
            m_generations.push_back(0u);
        }

        ++m_aliveCount;
        return Entity{idx, static_cast<u32>(m_generations[idx])};
    }

    bool EntityManager::destroy(Entity entity)
    {
        if (!isAlive(entity))
        {
            return false;
        }

        const u32 idx = entity.index();
        m_generations[idx] = static_cast<u16>((m_generations[idx] + 1u) & Entity::kGenMask);
        m_freeIndices.push_back(idx);
        --m_aliveCount;
        return true;
    }

    bool EntityManager::isAlive(Entity entity) const noexcept
    {
        if (entity.isNull())
        {
            return false;
        }

        const u32 idx = entity.index();
        return idx < m_generations.size() && m_generations[idx] == entity.generation();
    }

} // namespace ge::ecs
