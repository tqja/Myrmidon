#include "Search.h"
#include "Evaluate.h"
#include "MoveGen.h"
#include "Position.h"
#include "types.h"

int search(Position &pos, const int depth, int alpha, int beta) {
  if (depth == 0) {
    // should search captures at depth 0
    return evaluate(pos);
  }

  int best{-INF};
  for (const Move move : generateMoves(pos)) {
    StateInfo st{};
    pos.makeMove(move, st);

    if (!pos.kingLeftInCheck()) {
      const int score{-search(pos, depth - 1, -beta, -alpha)};
      if (score > best) {
        best = score;
        if (score > alpha) {
          alpha = score;
        }
      }
      if (score >= beta) {
        pos.unmakeMove(move);
        break;
      }
    }

    pos.unmakeMove(move);
  }
  return best;
}

Move rootSearch(Position &pos, const int depth) {
  Timer timer{};
  Move best_move{};
  for (size_t iter_depth = 1; iter_depth <= depth; iter_depth++) {
    timer.reset();
    Move iter_best_move{};
    int best_score{-INF};
    int alpha{-INF};

    for (const Move move : generateMoves(pos)) {
      StateInfo st{};
      pos.makeMove(move, st);


      if (!pos.kingLeftInCheck()) {
        const int score{-search(pos, iter_depth - 1, -alpha, INF)};
        if (score > best_score) {
          best_score = score;
          if (score > alpha) {
            alpha = score;
          }
          iter_best_move = move;
        }
      }

      pos.unmakeMove(move);

      if (timer.elapsed() >= 5) {
        return best_move;
      }
    }
    best_move = iter_best_move;
  }
  return best_move;
}
