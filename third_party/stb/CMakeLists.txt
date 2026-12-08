add_library(stb_image STATIC src/stb_image.cpp)

target_include_directories(stb_image SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(stb_image PRIVATE /w)
else()
    target_compile_options(stb_image PRIVATE -w)
endif()