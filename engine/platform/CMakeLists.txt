add_library(ge_platform STATIC
    src/Window.cpp
    src/Input.cpp
)
add_library(g_engine::platform ALIAS ge_platform)

target_include_directories(ge_platform PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ge_platform
    PUBLIC
        g_engine::core
        glm::glm
    PRIVATE
        glfw
)