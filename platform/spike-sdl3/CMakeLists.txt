# THROWAWAY spike (story #16). Off by default; CI does not build it.
find_package(SDL3 REQUIRED CONFIG)
add_executable(spike_sdl3 main.cpp)
target_link_libraries(spike_sdl3 PRIVATE core SDL3::SDL3)
