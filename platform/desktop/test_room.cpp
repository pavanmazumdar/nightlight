#include "test_room.hpp"

namespace nightlight {

void load_test_room(GameState& s) {
  TileMap& m = s.map;
  for (int x = 0; x < TileMap::kWidth; ++x) {
    m.set(x, 14, Tile::Solid);
    m.set(x, 15, Tile::Solid);
  }
  for (int y = 0; y < 14; ++y) {
    m.set(0, y, Tile::Solid);
    m.set(TileMap::kWidth - 1, y, Tile::Solid);
  }
  for (int x = 10; x < 14; ++x) m.set(x, 12, Tile::Solid);  // low ledge
  for (int x = 3; x < 8; ++x) m.set(x, 10, Tile::OneWay);   // jump up through, land on top
  for (int x = 9; x < 13; ++x) m.set(x, 7, Tile::OneWay);
  s.player.box.x = Fixed::from_int(2);
  s.player.box.y = Fixed::from_int(12);
}

}  // namespace nightlight
