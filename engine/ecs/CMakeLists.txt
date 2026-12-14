add_library(ge_ecs STATIC
    src/EntityManager.cpp
    src/World.cpp
)
add_library(g_engine::ecs ALIAS ge_ecs)

target_include_directories(ge_ecs PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ge_ecs PUBLIC
    g_engine::core
)