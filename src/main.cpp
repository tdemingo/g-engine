#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>
#include "Camara2D.hpp"
#include "Components.hpp"
#include "Physics.hpp"
#include "Shader.hpp"
#include "SpriteRenderer.hpp"
#include "Texture2D.hpp"

#include <ge/core/Assert.hpp>
#include <ge/core/Containers.hpp>
#include <ge/core/FileSystem.hpp>
#include <ge/core/Time.hpp>
#include <ge/core/Log.hpp>
#include <ge/core/Time.hpp>
#include <ge/ecs/World.hpp>
#include <ge/platform/Input.hpp>
#include <ge/platform/ActionMap.hpp>
#include <ge/platform/Window.hpp>
#include <algorithm>

enum class PlayerAction : ge::u8
{
    MoveX = 0,
    Jump,
    Quit,
    Count
};

int main()
{
    auto winResult = ge::platform::Window::create({
        .title  = "g-engine 2D Prototype",
        .width  = 800,
        .height = 600
    });
    if (!winResult)
    {
        ge::log::error("{}", winResult.error().message);
        return 1;
    }

    ge::platform::Window window = std::move(*winResult);
    ge::platform::Input  input(window);

    using ge::platform::GamepadAxis;
    using ge::platform::GamepadButton;
    using ge::platform::Key;

    ge::platform::ActionMap<PlayerAction> actions;
    actions.bindAxis(PlayerAction::MoveX, Key::A, Key::D);
    actions.bindAxis(PlayerAction::MoveX, Key::Left, Key::Right);
    actions.bindAxis(PlayerAction::MoveX, GamepadAxis::LeftX);

    actions.bindButton(PlayerAction::Jump, Key::Space);
    actions.bindButton(PlayerAction::Jump, GamepadButton::South);

    actions.bindButton(PlayerAction::Quit, Key::Escape);

    if (!gladLoadGL(ge::platform::Window::getGlProcAddress)) {
        ge::log::error("Failed to initialize GLAD");
        return 1;
    }
    glViewport(0, 0, window.framebufferWidth(), window.framebufferHeight());

    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    ge::ecs::World world;

    auto basicShader = Shader("assets/shaders/basic.vert", "assets/shaders/basic.frag");
    SpriteRenderer renderer(basicShader);
    Camara2D cam(static_cast<float>(window.width()), static_cast<float>(window.height()));

    float speed           = 300.0f;
    const float jumpForce = -650.0f;

    auto bgCloudsTexture    = Texture2D("assets/textures/background_clouds.png", GL_REPEAT);
    auto bgTreesTexture     = Texture2D("assets/textures/background_color_trees.png", GL_REPEAT);
    auto blockMiddleTexture = Texture2D("assets/textures/terrain_grass_horizontal_middle.png");
    auto blockLeftTexture   = Texture2D("assets/textures/terrain_grass_horizontal_left.png");
    auto blockRightTexture  = Texture2D("assets/textures/terrain_grass_horizontal_right.png");
    auto coinTexture        = Texture2D("assets/textures/coin_gold.png");

    auto characterTexture   = Texture2D("assets/textures/spritesheet-characters-default.png");

    SpriteFrame frameIdle  = { 0.0f,   258.0f, 128.0f, 128.0f };
    SpriteFrame frameJump  = { 129.0f, 258.0f, 128.0f, 128.0f };
    SpriteFrame frameWalkA = { 258.0f, 258.0f, 128.0f, 128.0f };
    SpriteFrame frameWalkB = { 387.0f, 258.0f, 128.0f, 128.0f };

    auto player = world.createEntity();
    BoxCollider playerCollider = { {64.0f, 76.0f}, {0.0f, 12.0f} };
    world.add<Transform>(player, 400.0f, 300.0f, 100.0f, 100.0f);
    world.add<Sprite>(player, &characterTexture, frameIdle, true);
    world.add<Collider>(player, playerCollider, false);
    world.add<RigidBody>(player);
    world.add<Animation>(player, frameIdle, frameJump, frameWalkA, frameWalkB);

    auto coin = world.createEntity();
    world.add<Transform>(coin, 600.0f, 450.0f, 48.0f, 48.0f);
    world.add<Sprite>(coin, &coinTexture);
    world.add<Collider>(coin, 40.0f, 40.0f, false);
    world.add<CoinTag>(coin);



    auto createBlock = [&](float x, float y, Texture2D* tex) {
        auto b = world.createEntity();
        world.add<Transform>(b, x, y, 64.0f, 64.0f);
        world.add<Sprite>(b, tex);
        world.add<Collider>(b, 64.0f, 64.0f, true);
    };

    for(int i = -5; i < 15; i++)
    {
        Texture2D* tex = &blockMiddleTexture;
        if (i == -5) tex = &blockLeftTexture;
        else if (i == 14) tex = &blockRightTexture;

        createBlock(static_cast<float>(i) * 64.0f, 568.0f, tex);
    }
    createBlock(256.0f, 504.0f, &blockMiddleTexture);
    createBlock(448.0f, 350.0f, &blockLeftTexture);
    createBlock(512.0f, 350.0f, &blockMiddleTexture);
    createBlock(576.0f, 350.0f, &blockRightTexture);

    std::vector<AABB> solidBoxes;
    for (auto [_, col, trans] : world.view<Collider, Transform>())
    {
        if(col.isSolid)
        {
            solidBoxes.push_back(col.box.getAABB(trans.pos));
        }
    }

    ge::HighResClock clock;
    ge::FixedTimestep timestep(1.0 / 60.0);

    while(!window.shouldClose())
    {
        timestep.accumulate(clock.tick());

        window.pollEvents();
        actions.poll(input);

        if(actions.consumePressed(PlayerAction::Quit))
        {
            window.setShouldClose(true);
        }

        const float moveX = actions.axis(PlayerAction::MoveX);

        while (timestep.consumeStep())
        {
            const float dt = timestep.fixedDeltaF32();

            auto& playerRB    = world.get<RigidBody>(player);
            auto& playerTrans = world.get<Transform>(player);
            auto& playerCol   = world.get<Collider>(player);

            if(playerRB.isGrounded && actions.consumePressed(PlayerAction::Jump))
            {
                playerRB.vel.y      = jumpForce;
                playerRB.isGrounded = false;
            }

            playerRB.vel.x = moveX * speed;
            playerRB.vel.y += playerRB.gravity * dt;
            playerRB.isGrounded = Physics::moveAndSlide(
                playerTrans.pos, playerRB.vel, playerCol.box, solidBoxes, dt
            );

            const AABB playerBox = playerCol.box.getAABB(playerTrans.pos);
            for (auto [coinEntity, _, coinTrans, coinCol] : world.view<CoinTag, Transform, Collider>())
            {
                if(Physics::checkOverlap(playerBox, coinCol.box.getAABB(coinTrans.pos)))
                {
                    world.destroyDeferred(coinEntity);
                    ge::log::info("Moneda recogida! (index={}, gen={})", coinEntity.index(), coinEntity.generation());                    
                }
            }
            world.flush();

            auto& playerSprite = world.get<Sprite>(player);
            auto& playerAnim   = world.get<Animation>(player);
            if (moveX != 0.0f)
            {
                playerSprite.flipX  = (moveX < 0.0f) ? -1.0f : 1.0f;
                playerAnim.timer   += dt;
                playerAnim.walkStep = static_cast<int>(playerAnim.timer / playerAnim.speed) % 2;
            }
            else
            {
                playerAnim.timer    = 0.0f;
                playerAnim.walkStep = 0;
            }

            if (!playerRB.isGrounded)
            {
                playerSprite.frame = playerAnim.frameJump;
            }
            else if (moveX != 0.0f)
            {
                playerSprite.frame = (playerAnim.walkStep == 0) 
                    ? playerAnim.frameWalkA 
                    : playerAnim.frameWalkB;
            }
            else
            {
                playerSprite.frame = playerAnim.frameIdle;
            }

            actions.decayBuffers(dt);
        }

        if (!window.isMinimized())
        {
            glViewport(0, 0, window.framebufferWidth(), window.framebufferHeight());
            // Drawing
            glClear(GL_COLOR_BUFFER_BIT);
            const auto& playerTrans = world.get<Transform>(player);
            cam.setCenter({playerTrans.pos.x, 486.0f});
            renderer.begin(cam.getProjection());

            // Background
            const float bgTileSize = 300.0f;
            renderer.draw(bgCloudsTexture,
                        {400.0f, 150.0f},
                        {800.0f, bgTileSize},
                        {(cam.getPosition().x * 0.1f) / bgTileSize, 0.0f},
                        {800.0f / bgTileSize, 1.0f});

            renderer.draw(bgTreesTexture,
                        {400.0f, 450.0f},
                        {800.0f, bgTileSize},
                        {(cam.getPosition().x * 0.25f) / bgTileSize, 0.0f},
                        {800.0f / bgTileSize, 1.0f});

            renderer.begin(cam.getViewProjection());

            for(auto [_, sprite, trans] : world.view<Sprite, Transform>())
            {
                if (sprite.useFrame)
                {
                    renderer.drawFrame(*sprite.texture, sprite.frame, trans.pos,
                    {trans.size.x * sprite.flipX, trans.size.y}
                    );
                }
                else
                {
                    renderer.draw(*sprite.texture, trans.pos, trans.size);
                }
            }
        }

        window.swapBuffers();
    }

    basicShader.Unbind();

    return 0;
}
