add_library(ge_core STATIC
    src/Time.cpp
    src/FileSystem.cpp
)
add_library(g_engine::core ALIAS ge_core)

target_include_directories(ge_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ge_core PUBLIC
    ge_project_options
)

if(MINGW)
    target_link_libraries(ge_core PUBLIC stdc++exp)
endif()