add_library(art_lookup INTERFACE)
target_include_directories(art_lookup INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_library(ios_shim ios/Core/nl_shim.cpp)
target_include_directories(ios_shim PUBLIC ios/Core/include)
target_link_libraries(ios_shim PRIVATE core art_lookup)  # art_lookup: this directory's headers

