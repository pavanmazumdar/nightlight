#include <array>
#include <cstdint>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

#include "check.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr std::string_view kBlank = "................";
constexpr std::string_view kFull = "################";

// Technical fixture, not a game level: 2x1 rooms, flat floor on row 13,
// a one-way platform across the room edge, one of each spawn.
constexpr std::array<RoomData, 2> kRooms = {{
    {0, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
            "..............--",
            kBlank,
            "..P....c........",
            kFull, kFull, kFull}},
    {1, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
            "--..............",
            kBlank,
            "....r....K....X.",
            kFull, kFull, kFull}},
}};
constexpr LevelData kFixture{2, 1, kRooms};

constexpr RoomData kEmptyRoom{0, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
                                     kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank}};

// Levels are large; keep them off the stack.
std::unique_ptr<Level> loaded(const LevelData& data) {
  auto level = std::make_unique<Level>();
  CHECK(load_level(data, *level) == LevelError::None);
  return level;
}

LevelError error_of(const LevelData& data) {
  auto level = std::make_unique<Level>();
  return load_level(data, *level);
}

// One room holding `row` as its first row.
LevelError error_of_row(std::string_view row) {
  RoomData room = kEmptyRoom;
  room.rows[0] = row;
  return error_of({1, 1, {&room, 1}});
}

void fixture_loads_tiles_and_spawns() {
  const auto l = loaded(kFixture);
  CHECK(l->map.width() == 32 && l->map.height() == 16);
  CHECK((l->start == TilePos{2, 12}));
  CHECK((l->exit == TilePos{30, 12}));
  CHECK(l->coins.count == 1 && (l->coins.items[0] == TilePos{7, 12}));
  CHECK(l->checkpoints.count == 1 && (l->checkpoints.items[0] == TilePos{25, 12}));
  CHECK(l->enemies.count == 1 && (l->enemies.items[0] == EnemySpawn{EnemyKind::RedDino, {20, 12}}));
  CHECK(l->map.at(15, 10) == Tile::OneWay && l->map.at(16, 10) == Tile::OneWay);
  CHECK(l->map.at(0, 13) == Tile::Solid && l->map.at(31, 13) == Tile::Solid);
  for (const TilePos p : {l->start, *l->exit, l->coins.items[0], l->enemies.items[0].pos}) {
    CHECK(l->map.at(p.x, p.y) == Tile::Empty);
  }
}

void loading_replaces_previous_contents() {
  const auto fresh = loaded(kFixture);
  auto reused = loaded(kFixture);
  CHECK(load_level(kFixture, *reused) == LevelError::None);
  CHECK(*reused == *fresh);
}

void bad_sizes_are_rejected() {
  for (const auto& [x, y] : {std::pair{0, 1}, {1, 0}, {17, 1}, {1, 9}, {-1, 1}}) {
    CHECK(error_of({x, y, kRooms}) == LevelError::BadSize);
  }
}

void largest_level_loads() {
  std::array<RoomData, 2> rooms = kRooms;
  rooms[1].x = 15;
  rooms[1].y = 7;
  const auto l = loaded({16, 8, rooms});
  CHECK(l->map.width() == 256 && l->map.height() == 128);
  CHECK((l->exit == TilePos{254, 124}));
}

void out_of_range_and_duplicate_rooms_are_rejected() {
  for (const auto& [x, y] : {std::pair{2, 0}, {0, 1}, {-1, 0}, {0, -1}}) {
    std::array<RoomData, 2> rooms = kRooms;
    rooms[1].x = x;
    rooms[1].y = y;
    CHECK(error_of({2, 1, rooms}) == LevelError::RoomOutOfRange);
  }
  std::array<RoomData, 2> same = kRooms;
  same[1].x = 0;
  CHECK(error_of({2, 1, same}) == LevelError::DuplicateRoom);
}

void bad_rows_are_rejected() {
  CHECK(error_of_row("...") == LevelError::BadRowLength);
  CHECK(error_of_row(".................") == LevelError::BadRowLength);
  CHECK(error_of_row("") == LevelError::BadRowLength);
  CHECK(error_of_row("?...............") == LevelError::UnknownTile);
}

void dino_kinds_load_and_unknown_is_rejected() {
  RoomData room = kEmptyRoom;
  room.rows[0] = "PXgr............";
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, {&room, 1}}, *level) == LevelError::None);
  CHECK(level->enemies.count == 2);
  CHECK((level->enemies.items[0] == EnemySpawn{EnemyKind::GreenDino, {2, 0}}));
  CHECK((level->enemies.items[1] == EnemySpawn{EnemyKind::RedDino, {3, 0}}));
  CHECK(error_of_row("PXe.............") == LevelError::UnknownTile);
}

void one_start_is_required_and_one_exit_is_optional() {
  CHECK(error_of_row("X...............") == LevelError::MissingStart);
  CHECK(error_of_row("P...............") == LevelError::None);
  CHECK(error_of_row("PPX.............") == LevelError::DuplicateStart);
  CHECK(error_of_row("PXX.............") == LevelError::DuplicateExit);
  CHECK(error_of({1, 1, {}}) == LevelError::MissingStart);
}

// A room with `count` copies of `c`, plus a start and an exit.
LevelError error_with(char c, int count) {
  std::array<std::array<char, 16>, 32> text{};
  for (auto& row : text) row.fill('.');
  for (int i = 0; i < count; ++i) text[static_cast<std::size_t>(i / 16)][static_cast<std::size_t>(i % 16)] = c;
  text[31][0] = 'P';
  text[31][1] = 'X';
  std::array<RoomData, 2> rooms = {kEmptyRoom, kEmptyRoom};
  rooms[1].x = 1;
  for (std::size_t r = 0; r < 32; ++r) rooms[r / 16].rows[r % 16] = {text[r].data(), 16};
  return error_of({2, 1, rooms});
}

void spawn_limits_are_enforced() {
  CHECK(error_with('r', Level::kMaxEnemies) == LevelError::None);
  CHECK(error_with('r', Level::kMaxEnemies + 1) == LevelError::TooManyEnemies);
  CHECK(error_with('c', Level::kMaxCoins) == LevelError::None);
  CHECK(error_with('c', Level::kMaxCoins + 1) == LevelError::TooManyCoins);
  CHECK(error_with('a', Level::kMaxPieces) == LevelError::None);
  CHECK(error_with('a', Level::kMaxPieces + 1) == LevelError::TooManyPieces);
  CHECK(error_with('K', Level::kMaxCheckpoints) == LevelError::None);
  CHECK(error_with('K', Level::kMaxCheckpoints + 1) == LevelError::TooManyCheckpoints);
}

void slots_without_a_room_are_solid() {
  const auto l = loaded({3, 2, kRooms});
  CHECK(l->map.at(32, 0) == Tile::Solid);
  CHECK(l->map.at(0, 16) == Tile::Solid);
  CHECK(l->map.at(47, 31) == Tile::Solid);
}

void sides_and_top_are_solid_and_below_is_open() {
  const auto l = loaded(kFixture);
  CHECK(l->map.at(-1, 5) == Tile::Solid);
  CHECK(l->map.at(32, 5) == Tile::Solid);
  CHECK(l->map.at(5, -1) == Tile::Solid);
  CHECK(l->map.at(5, 16) == Tile::Empty);
  CHECK(l->map.at(-1, 16) == Tile::Solid);
}

constexpr Fixed n(int v) { return Fixed::from_int(v); }

void room_edges_are_open_unless_the_neighbor_is_solid() {
  auto l = loaded(kFixture);
  const Box box{n(14), n(5), n(1), n(1)};
  const auto right = move_and_collide(l->map, box, n(4), n(0));
  CHECK(right.box.x == n(18) && !right.hits.right);
  const auto left = move_and_collide(l->map, right.box, -n(4), n(0));
  CHECK(left.box.x == n(14) && !left.hits.left);

  l->map.set(16, 5, Tile::Solid);
  const auto blocked = move_and_collide(l->map, box, n(4), n(0));
  CHECK(blocked.box.x == n(15) && blocked.hits.right);
}

void vertical_room_edges_are_open() {
  std::array<RoomData, 2> stacked = kRooms;
  stacked[0] = kEmptyRoom;
  stacked[1].x = 0;
  stacked[1].y = 1;
  stacked[1].rows[12] = "P.............X.";
  const auto l = loaded({1, 2, stacked});
  const auto down = move_and_collide(l->map, {n(5), n(14), n(1), n(1)}, n(0), n(4));
  CHECK(down.box.y == n(18) && !down.hits.down);
  const auto up = move_and_collide(l->map, down.box, n(0), -n(4));
  CHECK(up.box.y == n(14) && !up.hits.up);

  auto blocked = loaded({1, 2, stacked});
  blocked->map.set(5, 16, Tile::Solid);
  const auto stopped = move_and_collide(blocked->map, {n(5), n(14), n(1), n(1)}, n(0), n(4));
  CHECK(stopped.box.y == n(15) && stopped.hits.down);

}

void a_gap_in_the_bottom_row_is_a_pit() {
  std::array<RoomData, 2> gap = kRooms;
  for (const std::size_t row : {13u, 14u, 15u}) gap[0].rows[row] = "#####..#########";
  const auto l = loaded({2, 1, gap});
  const auto out = move_and_collide(l->map, {n(5), n(10), n(1), n(1)}, n(0), n(10));
  CHECK(out.box.y == n(20) && !out.hits.down);
}

void start_level_stands_the_player_on_the_start_cell() {
  const auto l = loaded(kFixture);
  GameState s(1);
  s.player.vx = n(1);
  start_level(s, *l);
  CHECK(s.map == l->map);
  CHECK(s.player.vx == Fixed());
  CHECK(s.player.box.y + s.player.box.h == n(13));
  CHECK(s.player.box.x.raw() == 2 * 65536 + 8192);  // centred in cell 2
  const auto r = replay(s, std::array<Input, 2>{});
  CHECK(r.player.on_ground);
}

std::uint64_t state_hash(const GameState& s) {
  Rng rng = s.rng;
  const Player& p = s.player;
  std::uint64_t h = 0xCBF29CE484222325ull;
  for (const std::uint64_t v :
       {s.tick, s.input_hash, std::uint64_t{rng.next()}, static_cast<std::uint64_t>(p.box.x.raw()),
        static_cast<std::uint64_t>(p.box.y.raw()), static_cast<std::uint64_t>(p.vx.raw()),
        static_cast<std::uint64_t>(p.vy.raw()), std::uint64_t{p.on_ground},
        static_cast<std::uint64_t>(p.coyote), static_cast<std::uint64_t>(p.buffer)}) {
    h = (h ^ v) * 0x100000001B3ull;
  }
  return h;
}

// Run right, jump once on the way, keep running into the second room.
std::vector<Input> run_across() {
  std::vector<Input> in;
  for (int i = 0; i < 150; ++i) in.push_back({.right = true, .a = i >= 60 && i < 75});
  return in;
}

// Pinned so a platform that diverges fails. Update it when movement or the fixture changes.
constexpr std::uint64_t kRunHash = 0x7f671fdb8c16008bull;

void replay_on_the_fixture_gives_the_same_hash() {
  const auto l = loaded(kFixture);
  GameState s(1);
  start_level(s, *l);
  const auto r = replay(s, run_across());
  CHECK(r.player.box.x > n(TileMap::kRoomSize));
  CHECK(r == replay(s, run_across()));
  CHECK(state_hash(r) == kRunHash);
}

}  // namespace

int main() {
  fixture_loads_tiles_and_spawns();
  loading_replaces_previous_contents();
  bad_sizes_are_rejected();
  largest_level_loads();
  out_of_range_and_duplicate_rooms_are_rejected();
  bad_rows_are_rejected();
  one_start_is_required_and_one_exit_is_optional();
  dino_kinds_load_and_unknown_is_rejected();
  spawn_limits_are_enforced();
  slots_without_a_room_are_solid();
  sides_and_top_are_solid_and_below_is_open();
  room_edges_are_open_unless_the_neighbor_is_solid();
  vertical_room_edges_are_open();
  a_gap_in_the_bottom_row_is_a_pit();
  start_level_stands_the_player_on_the_start_cell();
  replay_on_the_fixture_gives_the_same_hash();
}
