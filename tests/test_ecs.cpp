#include <ge/core/Log.hpp>
#include <ge/core/Types.hpp>
#include <ge/ecs/CommandBuffer.hpp>
#include <ge/ecs/World.hpp>

#include <memory>
#include <vector>

#define GE_CHECK(cond)                                                     \
    do {                                                                   \
        if (!(cond)) {                                                     \
            ge::log::error("TEST FAILED: ({})", #cond);                    \
            return false;                                                  \
        }                                                                  \
    } while (false)

namespace {

struct Position {
    ge::f32 x = 0.0f;
    ge::f32 y = 0.0f;
};

struct Velocity {
    ge::f32 vx = 0.0f;
    ge::f32 vy = 0.0f;
};

struct RareBossTag {
    ge::i32 phase = 1;
};

struct MoveOnlySecret {
    std::unique_ptr<ge::i32> code;
};

struct Coin {
    ge::i32 value = 0;
};

bool testGenerationRecycling() {
    ge::ecs::World world;
    std::vector<ge::ecs::Entity> initial;
    initial.reserve(1000u);

    for (ge::u32 i = 0u; i < 1000u; ++i) {
        initial.push_back(world.createEntity());
    }
    GE_CHECK(world.aliveCount() == 1000u);

    for (ge::usize i = 0u; i < initial.size(); i += 2u) {
        GE_CHECK(world.destroyEntity(initial[i]));
    }
    GE_CHECK(world.aliveCount() == 500u);

    std::vector<ge::ecs::Entity> recycled;
    recycled.reserve(500u);
    for (ge::u32 i = 0u; i < 500u; ++i) {
        const ge::ecs::Entity e = world.createEntity();
        GE_CHECK(e.index() < 1000u);
        GE_CHECK(e.generation() == 1u);
        GE_CHECK(world.isAlive(e));
        recycled.push_back(e);
    }

    for (ge::usize i = 0u; i < initial.size(); i += 2u) {
        GE_CHECK(!world.isAlive(initial[i]));
    }

    for (ge::usize i = 1u; i < initial.size(); i += 2u) {
        GE_CHECK(world.isAlive(initial[i]));
    }

    return true;
}

bool testMoveOnlySwapAndPop() {
    ge::ecs::World world;
    const ge::ecs::Entity first  = world.createEntity();
    const ge::ecs::Entity middle = world.createEntity();
    const ge::ecs::Entity last   = world.createEntity();

    world.add<MoveOnlySecret>(first, std::make_unique<ge::i32>(10));
    world.add<MoveOnlySecret>(middle, std::make_unique<ge::i32>(20));
    world.add<MoveOnlySecret>(last, std::make_unique<ge::i32>(99));

    GE_CHECK(world.destroyEntity(first));
    GE_CHECK(!world.has<MoveOnlySecret>(first));
    GE_CHECK(world.has<MoveOnlySecret>(last));
    GE_CHECK(*world.get<MoveOnlySecret>(last).code == 99);
    GE_CHECK(*world.get<MoveOnlySecret>(middle).code == 20);

    return true;
}

bool testSmallestPoolPivot() {
    ge::ecs::World world;

    for (ge::u32 i = 0u; i < 10000u; ++i) {
        const ge::ecs::Entity e = world.createEntity();
        world.add<Position>(e, static_cast<ge::f32>(i), 1.0f);

        if (i < 500u) {
            world.add<Velocity>(e, 2.0f, 3.0f);
        }
        if (i == 42u || i == 300u) {
            world.add<RareBossTag>(e, 2);
        }
    }

    ge::u32 visited = 0u;
    world.each<Position, Velocity, RareBossTag>(
        [&]([[maybe_unused]] ge::ecs::Entity e, Position& pos, Velocity& vel, RareBossTag& boss) {
            pos.x += vel.vx * static_cast<ge::f32>(boss.phase);
            ++visited;
        });

    GE_CHECK(visited == 2u);
    return true;
}

bool testCommandBufferDeferred() {
    ge::ecs::World         world;
    ge::ecs::CommandBuffer cmd;

    for (ge::i32 i = 0; i < 10; ++i) {
        const ge::ecs::Entity e = world.createEntity();
        world.add<Coin>(e, i);
    }

    world.each<Coin>([&](ge::ecs::Entity e, const Coin& coin) {
        if (coin.value >= 5) {
            cmd.destroyEntity(e);
        }
    });

    cmd.defer([](ge::ecs::World& w) {
        const ge::ecs::Entity bonus = w.createEntity();
        w.add<Coin>(bonus, 100);
    });

    GE_CHECK(world.aliveCount() == 10u);

    cmd.flush(world);

    GE_CHECK(world.aliveCount() == 6u);
    GE_CHECK(cmd.empty());
    return true;
}

}

bool testViewAndBuiltinDeferred() {
    ge::ecs::World world;
    for (ge::i32 i = 0; i < 6; ++i) {
        const auto e = world.createEntity();
        world.add<Coin>(e, i);
    }

    ge::i32 sum = 0;
    for (auto [e, coin] : world.view<Coin>()) {
        sum += coin.value;
        if (coin.value % 2 == 0) {
            world.destroyDeferred(e);
        }
    }
    GE_CHECK(sum == 15);
    GE_CHECK(world.aliveCount() == 6u);

    world.flush();
    GE_CHECK(world.aliveCount() == 3u);
    return true;
}

int main() {
    if (!testGenerationRecycling())    { return 1; }
    if (!testMoveOnlySwapAndPop())     { return 1; }
    if (!testSmallestPoolPivot())      { return 1; }
    if (!testCommandBufferDeferred())  { return 1; }
    if (!testViewAndBuiltinDeferred()) { return 1; }

    ge::log::info("All ge::ecs headless tests passed!");
    return 0;
}