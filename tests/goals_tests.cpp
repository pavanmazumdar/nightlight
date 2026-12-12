#include <array>
#include <memory>
#include <string_view>
#include <vector>

#include "check.hpp"
#include "replay.hpp"
#include "respawn.hpp"

using namespace nightlight;

namespace {

constexpr std::string_view kBlank = "................";
constexpr std::string_view kFull = "################";

// Technical fixture, not a game level: flat floor, two coins, an enemy, then the exit.
constexpr std::array<RoomData, 1> kRooms = {{
    {0, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
            kBlank, kBlank,
            ".P..c..c..X...r.",
            kFull, kFull, kFull}},
}};

// Technical fixture: four pieces in a row, then the exit.
constexpr std::array<RoomData, 1> kPieceRooms = {{
    {0, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
            kBlank, kBlank,
            ".P.a.a.a.a.X....",
            kFull, kFull, kFull}},
}};

GameState started() {
  auto level = std::make_unique<Level>();  // too big for the stack
  CHECK(load_level({1, 1, kRooms}, *level) == LevelError::None);
  GameState s(1);
  start_level(s, *level);
  return s;
}

constexpr Fixed raw(int v) { return Fixed::from_raw(v); }
constexpr Fixed n(int v) { return Fixed::from_int(v); }

GameState started_with_pieces() {
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, kPieceRooms}, *level) == LevelError::None);
  GameState s(1);
  start_level(s, *level);
  return s;
}

std::vector<Input> run_right(int ticks) { return std::vector<Input>(static_cast<std::size_t>(ticks), {.right = true}); }

// Goals after a box of one raw unit square at (x, y).
Goals touched(Fixed x, Fixed y) {
  Goals g = started().goals;
  step_goals(g, {x, y, raw(1), raw(1)});
  return g;
}

void a_level_starts_with_nothing_collected() {
  const GameState s = started();
  CHECK(s.goals.coins.count == 2 && s.goals.collected_count == 0);
  CHECK(!s.goals.complete);
}

void the_coin_box_is_12_px_centred_in_its_cell() {
  CHECK((coin_box({4, 12}) == Box{n(4) + raw(8192), n(12) + raw(8192), raw(49152), raw(49152)}));
  const Fixed in = n(4) + raw(8192), top = n(12) + raw(8192);
  CHECK(touched(in, top).collected_count == 1);
  CHECK(touched(in - raw(1), top).collected_count == 0);  // only touching the edge
  CHECK(touched(in + raw(49152), top).collected_count == 0);
  CHECK(touched(in, top - raw(1)).collected_count == 0);
  CHECK(touched(in, top + raw(49152)).collected_count == 0);
}

void the_exit_is_its_cell_and_the_one_above() {
  CHECK((started().goals.exit == Box{n(10), n(11), n(1), n(2)}));
  CHECK(touched(n(10), n(11)).complete);
  CHECK(touched(n(11) - raw(1), n(13) - raw(1)).complete);
  CHECK(!touched(n(10), n(11) - raw(1)).complete);
  CHECK(!touched(n(10) - raw(1), n(12)).complete);
  CHECK(!touched(n(11), n(12)).complete);
}

void a_level_without_an_exit_cannot_be_completed() {
  auto level = std::make_unique<Level>();  // too big for the stack
  level->start = {0, 0};
  Goals g = make_goals(*level);
  step_goals(g, {n(0), n(0), n(1), n(1)});
  CHECK(!g.complete);
}

void running_over_a_coin_collects_it_once() {
  const GameState s = started();
  Goals g = s.goals;
  const Box on_coin = coin_box(g.coins.items[0]);
  step_goals(g, on_coin);
  step_goals(g, on_coin);
  CHECK(g.collected_count == 1 && g.collected[0] && !g.collected[1]);

  const GameState r = replay(s, run_right(25));
  CHECK(r.goals.collected_count == 1 && r.goals.collected[0]);
}

// Respawn arrives with story #34; it puts the player back without restarting the level.
void collected_coins_survive_a_player_reset() {
  const GameState start = started();
  GameState s = replay(start, run_right(25));
  s.player = start.player;
  const GameState r = replay(s, std::array<Input, 5>{});  // stands at the start, off the coins
  CHECK(r.goals.collected_count == 1 && r.goals.collected[0]);
}

void restarting_the_level_resets_goals() {
  GameState s = replay(started(), run_right(200));
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, kRooms}, *level) == LevelError::None);
  start_level(s, *level);
  CHECK(s.goals == started().goals);
}

void reaching_the_exit_completes_and_freezes_everything() {
  const GameState done = replay(started(), run_right(200));
  CHECK(done.goals.complete);
  CHECK(done.goals.collected_count == 2);
  CHECK(done.tick < 200);
  CHECK(done.player.box.x < n(11));  // stopped in the doorway
  const std::array<Input, 3> more = {{{.left = true}, {.a = true}, {}}};
  CHECK(replay(done, more) == done);
}

void pieces_are_loaded_and_collected_once() {
  const GameState s = started_with_pieces();
  CHECK(s.goals.pieces.count == 4 && s.goals.pieces_held == 0);
  Goals g = s.goals;
  const Box on_piece = coin_box(g.pieces.items[0]);
  step_goals(g, on_piece);
  step_goals(g, on_piece);
  CHECK(g.pieces_held == 1 && g.piece_held[0] && g.collected_count == 0);
}

void the_exit_stays_closed_at_three_of_four() {
  Goals g = started_with_pieces().goals;
  for (int i = 0; i < 3; ++i) step_goals(g, coin_box(g.pieces.items[static_cast<std::size_t>(i)]));
  CHECK(g.pieces_held == 3);
  step_goals(g, g.exit);
  CHECK(!g.complete);
  step_goals(g, coin_box(g.pieces.items[3]));
  step_goals(g, g.exit);
  CHECK(g.complete);
}

void running_through_collects_all_pieces_and_opens_the_exit() {
  const GameState done = replay(started_with_pieces(), run_right(200));
  CHECK(done.goals.pieces_held == 4 && done.goals.complete);
}

void held_pieces_survive_a_respawn() {
  GameState s = replay(started_with_pieces(), run_right(40));
  CHECK(s.goals.pieces_held > 0 && !s.goals.complete);
  const Goals before = s.goals;
  restart_at_checkpoint(s);
  CHECK(s.goals == before);
  return_to_ledge(s);
  CHECK(s.goals == before);
}

void replays_are_deterministic() {
  CHECK(replay(started(), run_right(200)) == replay(started(), run_right(200)));
}

}  // namespace

int main() {
  a_level_starts_with_nothing_collected();
  the_coin_box_is_12_px_centred_in_its_cell();
  the_exit_is_its_cell_and_the_one_above();
  a_level_without_an_exit_cannot_be_completed();
  running_over_a_coin_collects_it_once();
  collected_coins_survive_a_player_reset();
  restarting_the_level_resets_goals();
  reaching_the_exit_completes_and_freezes_everything();
  pieces_are_loaded_and_collected_once();
  the_exit_stays_closed_at_three_of_four();
  running_through_collects_all_pieces_and_opens_the_exit();
  held_pieces_survive_a_respawn();
  replays_are_deterministic();
}
