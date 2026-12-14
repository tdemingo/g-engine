#pragma once

#include <ge/core/Assert.hpp>
#include <ge/core/Types.hpp>
#include <ge/ecs/Entity.hpp>
#include <ge/ecs/IComponentPool.hpp>

#include <limits>
#include <utility>
#include <vector>

namespace ge::ecs
{

    template <typename T>
    class SparsePool final : public IComponentPool
    {
    public:
        static constexpr u32 kInvalidIndex = std::numeric_limits<u32>::max();

        template <typename... Args>
        T& emplace(Entity e, Args&&... args)
        {
            GE_ASSERT(!e.isNull(), "Cannot add component to null entity");
            
            const u32 entityIdx = e.index();
            if (entityIdx >= m_sparse.size())
            {
                m_sparse.resize(static_cast<usize>(entityIdx) + 1u, kInvalidIndex);
            }

            if (m_sparse[entityIdx] != kInvalidIndex)
            {
                const u32 denseIdx = m_sparse[entityIdx];
                m_dense[denseIdx]  = T{std::forward<Args>(args)...};
                m_denseEntities[denseIdx] = e;
                return m_dense[denseIdx];
            }

            const u32 denseIdx = static_cast<u32>(m_dense.size());
            m_dense.emplace_back(std::forward<Args>(args)...);
            m_denseEntities.push_back(e);
            m_sparse[entityIdx] = denseIdx;
            return m_dense.back();
        }

        [[nodiscard]] bool has(Entity e) const noexcept 
        {
            if (e.isNull())
            {
                return false;
            }
            const u32 entityIdx = e.index();
            if (entityIdx >= m_sparse.size())
            {
                return false;
            }
            const u32 denseIdx = m_sparse[entityIdx];
            return denseIdx != kInvalidIndex && m_denseEntities[denseIdx] == e;
        }

        [[nodiscard]] T& get(Entity e)
        {
            GE_ASSERT(has(e), "Entity does not have this component");
            return m_dense[m_sparse[e.index()]];
        }

        [[nodiscard]] const T& get(Entity e) const
        {
            GE_ASSERT(has(e), "Entity does not have this component");
            return m_dense[m_sparse[e.index()]];
        }

        void remove(Entity e)
        {
            if (!has(e))
            {
                return;
            }
            removeIfPresent(e.index());
        }

        void removeIfPresent(u32 entityIdx) override 
        {
            if (entityIdx >= m_sparse.size() || m_sparse[entityIdx] == kInvalidIndex)
            {
                return;
            }

            const u32 denseIdx = m_sparse[entityIdx];
            const u32 lastIdx  = static_cast<u32>(m_dense.size() - 1u);

            if(denseIdx != lastIdx)
            {
                const Entity movedEntity      = m_denseEntities[lastIdx];
                m_dense[denseIdx]             = std::move(m_dense[lastIdx]);
                m_denseEntities[denseIdx]     = movedEntity;
                m_sparse[movedEntity.index()] = denseIdx;
            }

            m_sparse[entityIdx] = kInvalidIndex;
            m_dense.pop_back();
            m_denseEntities.pop_back();
        }

        [[nodiscard]] usize size() const noexcept override
        {
            return m_dense.size();
        }

        [[nodiscard]] const std::vector<Entity>& entities() const noexcept
        {
            return m_denseEntities;
        }

        [[nodiscard]] std::vector<T>& data() noexcept
        {
            return m_dense;
        }

        [[nodiscard]] const std::vector<T>& data() const noexcept
        {
            return m_dense;
        }

    private:
        std::vector<T>      m_dense;
        std::vector<Entity> m_denseEntities;
        std::vector<u32>    m_sparse;
    };

}