add_library(core update.cpp collision.cpp player.cpp level.cpp camera.cpp goals.cpp enemies.cpp combat.cpp checkpoints.cpp restart.cpp)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
