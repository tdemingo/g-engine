#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>
#include "Camara2D.hpp"
#include "Components.hpp"
#include "ECS.hpp"
#include "Physics.hpp"
#include "Shader.hpp"
#include "SpriteRenderer.hpp"
#include "Texture2D.hpp"
#include "Window.hpp"

#include <ge/core/Assert.hpp>
#include <ge/core/Containers.hpp>
#include <ge/core/FileSystem.hpp>
#include <ge/core/Time.hpp>

int main()
{
    Window w(800, 600, "OpenGL Test");
    if (!w.isValid()) return 1;

    ge::log::info("g-engine core listo! Ventana {}x{}", 800, 600);
    GE_ASSERT(1 + 1 == 2, "La matematica funciona");
    ge::log::info("std::hive disponible: {}", GE_HAS_STD_HIVE);
    ge::log::info("Tag embebido (#embed): {}", ge::fs::embeddedEngineTag());

    if (auto res = ge::fs::readText("no_existe.txt"); !res) {
        ge::log::warn("Esperado fallo controlado: {}", res.error().message);
    }

    ge::FixedTimestep ts(1.0 / 60.0);
    int steps = 0;
    for (int i = 0; i < 100; ++i) { // 100 frames de 10ms = 1.0 segundo exacto
        ts.accumulate(0.01);
        while (ts.consumeStep()) { ++steps; }
    }
    ge::log::info("Pasos en 1.0s a 60Hz: {} (esperado: 60)", steps);

    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Registry reg;

    auto basicShader = Shader("assets/shaders/basic.vert", "assets/shaders/basic.frag");
    SpriteRenderer renderer(basicShader);

    Camara2D cam(static_cast<float>(w.getWidth()), static_cast<float>(w.getHeight()));

    float speed = 300.0f;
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

    Entity player = reg.createEntity();
    BoxCollider playerCollider = { {64.0f, 76.0f}, {0.0f, 12.0f} };
    reg.add<Transform>(player, 400.0f, 300.0f, 100.0f, 100.0f);
    reg.add<Sprite>(player, &characterTexture, frameIdle, true);
    reg.add<Collider>(player, playerCollider, false);
    reg.add<RigidBody>(player);
    reg.add<Animation>(player, frameIdle, frameJump, frameWalkA, frameWalkB);

    Entity coin = reg.createEntity();
    reg.add<Transform>(coin, 600.0f, 450.0f, 48.0f, 48.0f);
    reg.add<Sprite>(coin, &coinTexture);
    reg.add<Collider>(coin, 40.0f, 40.0f, false);

    auto createBlock = [&](float x, float y, Texture2D* tex) {
        Entity b = reg.createEntity();
        reg.add<Transform>(b, x, y, 64.0f, 64.0f);
        reg.add<Sprite>(b, tex);
        reg.add<Collider>(b, 64.0f, 64.0f, true);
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
    for (Entity e : reg.view<Collider, Transform>())
    {
        auto& col   = reg.get<Collider>(e);
        auto& trans = reg.get<Transform>(e);
        if (col.isSolid)
        {
            solidBoxes.push_back(col.box.getAABB(trans.pos));
        }
    }

    double lastFrameTime = w.getTime();
    const float MAX_DELTA = 0.05f;
    while(!w.shouldClose())
    {
        double currentFrameTime = w.getTime();
        float deltaTime = static_cast<float>(currentFrameTime - lastFrameTime);
        lastFrameTime = currentFrameTime;
        if (deltaTime > MAX_DELTA)
            deltaTime = MAX_DELTA;


        w.pollEvents();

        if(w.keyIsPressed(GLFW_KEY_ESCAPE))
            w.setShouldClose(true);

        auto& playerRB = reg.get<RigidBody>(player);
        auto& playerTrans = reg.get<Transform>(player);
        auto& playerCol = reg.get<Collider>(player);

        float moveX = 0.0f;
        if(w.keyIsPressed(GLFW_KEY_A)) moveX -= 1.0f;
        if(w.keyIsPressed(GLFW_KEY_D)) moveX += 1.0f;

        if (w.keyIsPressed(GLFW_KEY_SPACE) && playerRB.isGrounded)
        {
            playerRB.vel.y = jumpForce;
            playerRB.isGrounded = false;
        }

        glClear(GL_COLOR_BUFFER_BIT);

        playerRB.vel.x = moveX * speed;
        playerRB.vel.y += playerRB.gravity * deltaTime;

        playerRB.isGrounded = Physics::moveAndSlide(playerTrans.pos, playerRB.vel, playerCol.box, solidBoxes, deltaTime);

        if (reg.has<Collider>(coin))
        {
            auto& coinTrans = reg.get<Transform>(coin);
            auto& coinCol   = reg.get<Collider>(coin);

            if (Physics::checkOverlap(playerCol.box.getAABB(playerTrans.pos), coinCol.box.getAABB(coinTrans.pos)))
            {
                reg.destroyEntity(coin);
                std::cout << "Moneda recogida!" << std::endl;
            }
        }

        auto& playerSprite = reg.get<Sprite>(player);
        auto& playerAnim   = reg.get<Animation>(player);
        if (moveX != 0.0f)
        {
            playerSprite.flipX = moveX;
            playerAnim.timer += deltaTime;
            playerAnim.walkStep = static_cast<int>(playerAnim.timer / playerAnim.speed) % 2;
        }
        else
        {
            playerAnim.timer = 0.0f;
            playerAnim.walkStep = 0;
        }

        if (!playerRB.isGrounded)
            playerSprite.frame = playerAnim.frameJump;
        else if (moveX != 0)
            playerSprite.frame = (playerAnim.walkStep == 0) ? playerAnim.frameWalkA : playerAnim.frameWalkB;
        else
            playerSprite.frame = playerAnim.frameIdle;

        // Drawing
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

        for(Entity e: reg.view<Sprite, Transform>())
        {
            auto& sprite = reg.get<Sprite>(e);
            auto& trans = reg.get<Transform>(e);

            if(sprite.useFrame)
                renderer.drawFrame(*sprite.texture, sprite.frame, trans.pos, { trans.size.x * sprite.flipX, trans.size.y });
            else
                renderer.draw(*sprite.texture, trans.pos, trans.size);
        }

        w.swapBuffers();
    }

    basicShader.Unbind();

    return 0;
}
