add_library(ge_project_options INTERFACE)
target_compile_features(ge_project_options INTERFACE cxx_std_26)

option(GE_ENABLE_REFLECTION  "Habilitar reflexion estatica experimental C++26 (-freflection)" OFF)
option(GE_ENABLE_CONTRACTS   "Habilitar contratos experimentales C++26 (-fcontracts)" OFF)
option(GE_WARNINGS_AS_ERRORS "Tratar warnings como errores (-Werror)" OFF)

if(MSVC)
    target_compile_options(ge_project_options INTERFACE
        /W4
        /permissive-
        /Zc:__cplusplus
    )
    if(GE_WARNINGS_AS_ERRORS)
        target_compile_options(ge_project_options INTERFACE /WX)
    endif()
else()
    target_compile_options(ge_project_options INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
    )
    if(GE_WARNINGS_AS_ERRORS)
        target_compile_options(ge_project_options INTERFACE -Werror)
    endif()
    if(GE_ENABLE_REFLECTION)
        target_compile_options(ge_project_options INTERFACE -freflection)
    endif()
    if(GE_ENABLE_CONTRACTS)
        target_compile_options(ge_project_options INTERFACE -fcontracts)
    endif()
endif()