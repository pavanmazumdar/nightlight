// C++ only, for tests: picks the level the next nl_start loads, in place of level 1.
#pragma once

#include "level.hpp"

void nl_use_level(const nightlight::LevelData& data);  // `data` must outlive the game
