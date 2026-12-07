#pragma once

#include "Physics.hpp"
#include "SpriteRenderer.hpp"
#include "Texture2D.hpp"
#include "ECS.hpp"
#include <glm/glm.hpp>

struct Transform
{
    glm::vec2 pos  = {  0.0f,  0.0f };
    glm::vec2 size = { 64.0f, 64.0f };

    Transform() = default;
    Transform(glm::vec2 p, glm::vec2 s = { 64.0f, 64.0f }) : pos(p), size(s) {};
    Transform(float x, float y, float w = 64.0f, float h = 64.0f) : pos(x, y), size(w, h) {};
};

struct Sprite
{
    Texture2D* texture = nullptr;
    SpriteFrame frame  = { 0.0f, 0.0f, 0.0f, 0.0f };
    bool useFrame      = false;
    float flipX        = 1.0f;
};

struct Collider
{
    BoxCollider box;
    bool isSolid = true;

    Collider() = default;
    Collider(BoxCollider b, bool solid = true) : box(b), isSolid(solid) {}
    Collider(float w, float h, bool solid = true) : box{ {w, h}, {0.0f, 0.0f} }, isSolid(solid) {}
};

struct RigidBody
{
    glm::vec2 vel   = { 0.0f, 0.0f };
    float gravity   = 1200.0f;
    bool isGrounded = false;
};

struct Animation
{
    SpriteFrame frameIdle;
    SpriteFrame frameJump;
    SpriteFrame frameWalkA;
    SpriteFrame frameWalkB;
    float timer = 0.0f;
    float speed = 0.15f;
    int walkStep = 0;
};

using Registry = RegistryImpl<
    Transform,
    Sprite,
    Collider,
    RigidBody,
    Animation
>;
