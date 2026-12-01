add_library(core update.cpp collision.cpp player.cpp level.cpp camera.cpp goals.cpp enemies.cpp combat.cpp bounce_boost.cpp checkpoints.cpp hazards.cpp respawn.cpp)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
