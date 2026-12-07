#include "Physics.hpp"

#include <cmath>

namespace Physics
{
    glm::vec2 getOverlap(const AABB& a, const AABB& b)
    {
        glm::vec2 halfA = a.size / 2.0f;
        glm::vec2 halfB = b.size / 2.0f;

        float overlapX = (halfA.x + halfB.x) - std::abs(a.pos.x - b.pos.x);
        float overlapY = (halfA.y + halfB.y) - std::abs(a.pos.y - b.pos.y);

        return { overlapX, overlapY };
    }

    bool checkOverlap(const AABB& a, const AABB& b)
    {
        glm::vec2 overlap = getOverlap(a, b);
        return overlap.x > 0.0f && overlap.y > 0.0f;
    }

    bool moveAndSlide(
        glm::vec2& pos,
        glm::vec2& vel,
        const BoxCollider& collider,
        const std::vector<AABB>& solids,
        float deltaTime)
    {
        pos.x += vel.x * deltaTime;

        for (const auto& solid : solids)
        {
            glm::vec2 overlap = getOverlap(collider.getAABB(pos), solid);
            if (overlap.x > 0.0f && overlap.y > 0.0f)
            {
                if (vel.x > 0.0f)
                    pos.x -= overlap.x;
                else if(vel.x < 0.0f)
                    pos.x += overlap.x;
            }
        }

        pos.y += vel.y * deltaTime;
        for (const auto& solid : solids)
        {
            glm::vec2 overlap = getOverlap(collider.getAABB(pos), solid);

            if (overlap.x > 0.0f && overlap.y > 0.0f)
            {
                if (vel.y > 0.0f)
                {
                    pos.y -= overlap.y;
                    vel.y = 0.0f;
                }
                else if (vel.y < 0.0f)
                {
                    pos.y += overlap.y;
                    vel.y = 0.0f;
                }
            }
        }

        bool isGrounded = false;
        if (vel.y >= 0.0f)
        {
            AABB feetSensor = collider.getAABB({ pos.x, pos.y + 1.0f });
            for (const auto& solid : solids)
            {
                if (checkOverlap(feetSensor, solid))
                {
                    isGrounded = true;
                    break;
                }
            }
        }

        return isGrounded;
    }
}
