#include "Attacks.h"
#include "Move.h"
#include "Position.h"
#include "Zobrist.h"
#include "perft.h"
#include "Search.h"
#include "Evaluate.h"

const std::string fen =
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";

int main() {
  Attacks::init();
  Zobrist::init();

  Position pos{};
  StateInfo st{};
  pos.set(fen, &st);
  pos.print();

  StateInfo new_st{};
  const Move m{rootSearch(pos, 4, 5)};
  pos.makeMove(m, new_st);
  pos.print();
  // std::cout << perft(pos, 4) << '\n';

  return 0;
}
