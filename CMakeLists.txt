cmake_minimum_required(VERSION 3.28)
project(g-engine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/CompilerWarnings.cmake)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_subdirectory(third_party/glad)
add_subdirectory(third_party/stb)
add_subdirectory(engine/core)
add_subdirectory(engine/ecs)
add_subdirectory(engine/platform)

add_executable(main
    src/main.cpp
    src/Shader.cpp
    src/Window.cpp
    src/Texture2D.cpp
    src/SpriteRenderer.cpp
    src/Camara2D.cpp
    src/Physics.cpp
)

target_include_directories(main PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(main PRIVATE
    ge_project_options
    g_engine::core
    g_engine::ecs
    glad
    stb_image
    OpenGL::GL
    glfw
    glm::glm
)

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:main>/assets
)

enable_testing()
add_subdirectory(tests)
