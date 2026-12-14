#pragma once

#include <ge/core/Types.hpp>
#include <ge/ecs/Entity.hpp>

#include <vector>

namespace ge::ecs
{

    class EntityManager 
    {
        public:
            [[nodiscard]] Entity create();
            bool destroy(Entity entity);

            [[nodiscard]] bool isAlive(Entity entity) const noexcept;
            [[nodiscard]] u32  aliveCount() const noexcept { return m_aliveCount; }
        
        private:
            std::vector<u16> m_generations;
            std::vector<u32> m_freeIndices;
            u32              m_aliveCount = 0u;
    };

}