// Level 1 (docs/features/010-level-1.md), room 1 so far. Legend: level.hpp.
#pragma once

#include <array>

#include "level.hpp"

namespace nightlight {

inline constexpr std::array<RoomData, 1> kLevel1Rooms = {{
    {0, 0, {
        "................",
        "................",
        "............X...",
        ".........#######",
        ".ccc.....#######",
        "#######........#",
        "#######........#",
        "...........ccc.#",
        ".........#######",
        ".........#######",
        ".ccc...........#",
        "#######........#",
        "#######........#",
        "#######.....P..#",
        "################",
        "################",
    }},
}};

inline constexpr LevelData kLevel1{1, 1, kLevel1Rooms};

}  // namespace nightlight
