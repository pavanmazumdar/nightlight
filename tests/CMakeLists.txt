foreach(t core_tests replay_tests collision_tests player_tests)
  add_executable(${t} ${t}.cpp)
  target_link_libraries(${t} PRIVATE core)
  add_test(NAME ${t} COMMAND ${t})
endforeach()

add_executable(art_lookup_tests art_lookup_tests.cpp)
target_link_libraries(art_lookup_tests PRIVATE art_lookup)
add_test(NAME art_lookup_tests COMMAND art_lookup_tests)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME scenery_art_tests
         COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/scenery_art_tests.py)
