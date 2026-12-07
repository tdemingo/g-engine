#pragma once

#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
#include <tuple>

using Entity = uint32_t;

template <typename T>
class ComponentPool
{
    std::vector<T>      m_dense;
    std::vector<Entity> m_denseEntities;
    std::vector<int>    m_sparse;

public:
    template<typename... Args>
    T& add(Entity e, Args&&... args)
    {
        if (e >= m_sparse.size())
        {
            m_sparse.resize(e + 1, -1);
        }

        T component{ std::forward<Args>(args)... };

        if (m_sparse[e] != -1)
        {
            m_dense[m_sparse[e]] = component;
            return m_dense[m_sparse[e]];
        }

        m_sparse[e] = static_cast<int>(m_dense.size());
        m_dense.push_back(component);
        m_denseEntities.push_back(e);
        return m_dense.back();
    };

    T& get(Entity e)
    {
        assert(has(e) && "Error: la entidad no tiene este componente");
        return m_dense[m_sparse[e]];
    };

    const T& get(Entity e) const
    {
        assert(has(e) && "Error: la entidad no tiene este componente");
        return m_dense[m_sparse[e]];
    };

    bool has(Entity e) const
    {
        return e < m_sparse.size() && m_sparse[e] != -1;
    };

    void remove(Entity e)
    {
        if (!has(e))
            return;

        int indexToRemove = m_sparse[e];
        int lastIndex     = static_cast<int>(m_dense.size()) - 1;
        Entity lastEntity = m_denseEntities[lastIndex];

        m_dense[indexToRemove] = m_dense[lastIndex];
        m_denseEntities[indexToRemove] = lastEntity;

        m_sparse[lastEntity]  = indexToRemove;

        m_sparse[e] = -1;

        m_dense.pop_back();
        m_denseEntities.pop_back();
    };

    const std::vector<Entity>& getEntities() const
    {
        return m_denseEntities;
    };
};

template <typename... Components>
class RegistryImpl
{
    Entity m_nextEntityID = 0;
    std::tuple<ComponentPool<Components>...> m_pools;

    template <typename T>
    ComponentPool<T>& getPool()
    {
        return std::get<ComponentPool<T>>(m_pools);
    }

    template <typename T>
    const ComponentPool<T>& getPool() const
    {
        return std::get<ComponentPool<T>>(m_pools);
    }
public:
    Entity createEntity()
    {
        return m_nextEntityID++;
    }

    template <typename T, typename... Args>
    T& add(Entity e, Args&&... args)
    {
        return getPool<T>().add(e, std::forward<Args>(args)...);
    }

    template <typename T>
    bool has(Entity e) const
    {
        return getPool<T>().has(e);
    }

    template <typename T>
    T& get(Entity e)
    {
        return getPool<T>().get(e);
    }

    template <typename T>
    const T& get(Entity e) const
    {
        return getPool<T>().get(e);
    }

    template <typename T>
    void remove(Entity e)
    {
        getPool<T>().remove(e);
    }

    template <typename T>
    const std::vector<Entity>& view() const
    {
        return getPool<T>().getEntities();
    }

    template <typename First, typename Second, typename... Rest>
    std::vector<Entity> view() const
    {
        std::vector<Entity> result;
        for (Entity e: getPool<First>().getEntities())
        {
            if (has<Second>(e) && (has<Rest>(e) && ...))
            {
                result.push_back(e);
            }
        }
        return result;
    }

    void destroyEntity(Entity e)
    {
        (getPool<Components>().remove(e), ...);
    }
};
