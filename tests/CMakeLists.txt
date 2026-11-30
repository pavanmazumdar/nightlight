foreach(t core_tests replay_tests collision_tests player_tests level_tests camera_tests goals_tests enemy_tests combat_tests health_tests)
  add_executable(${t} ${t}.cpp)
  target_link_libraries(${t} PRIVATE core)
  add_test(NAME ${t} COMMAND ${t})
endforeach()

add_executable(art_lookup_tests art_lookup_tests.cpp)
target_link_libraries(art_lookup_tests PRIVATE art_lookup)
add_test(NAME art_lookup_tests COMMAND art_lookup_tests)

# Art tool tests; need Pillow in the python3 on PATH.
find_program(PYTHON3 python3 REQUIRED)
foreach(t hero_frames_tests scenery_art_tests)
  add_test(NAME ${t} COMMAND ${PYTHON3} -B ${CMAKE_CURRENT_SOURCE_DIR}/${t}.py)
endforeach()

add_executable(animation_tests animation_tests.cpp)
target_link_libraries(animation_tests PRIVATE art_lookup)
add_test(NAME animation_tests COMMAND animation_tests)

add_executable(shim_tests shim_tests.cpp)
target_link_libraries(shim_tests PRIVATE ios_shim)
add_test(NAME shim_tests COMMAND shim_tests)
