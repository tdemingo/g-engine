add_executable(ge_ecs_tests
    test_ecs.cpp
)

target_link_libraries(ge_ecs_tests PRIVATE
    g_engine::ecs
)

add_test(NAME EcsHeadlessTests COMMAND ge_ecs_tests)