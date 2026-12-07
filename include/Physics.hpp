#pragma once

#include <glm/glm.hpp>
#include <vector>

struct AABB
{
    glm::vec2 pos;
    glm::vec2 size;
};

struct BoxCollider
{
    glm::vec2 size;
    glm::vec2 offset = { 0.0f, 0.0f };

    AABB getAABB(glm::vec2 entityPos) const
    {
        return { entityPos + offset, size };
    }
};

namespace Physics
{
    glm::vec2 getOverlap(const AABB& a, const AABB& b);

    bool checkOverlap(const AABB& a, const AABB& b);

    bool moveAndSlide(
        glm::vec2& pos,
        glm::vec2& vel,
        const BoxCollider& collider,
        const std::vector<AABB>& solids,
        float deltaTime);
}
