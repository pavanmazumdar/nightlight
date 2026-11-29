find_package(SDL3 CONFIG REQUIRED)
add_executable(nightlight_desktop main.cpp test_room.cpp)
target_link_libraries(nightlight_desktop PRIVATE core SDL3::SDL3)
