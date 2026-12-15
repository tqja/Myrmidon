#include "Search.h"
#include "Evaluate.h"
#include "types.h"
#include "MoveGen.h"
#include "Position.h"

int search(Position &pos, const int ply, const int depth, int alpha, int beta, const Timer &timer, const double time_limit, bool &stop) {
  if (timer.elapsed() >= time_limit) {
    stop = true;
    return 0;
  }
  if (depth == 0) {
    // should search captures at depth 0
    return evaluate(pos);
  }

  int best{-INF};
  const bool in_check{ pos.inCheck() };
  int legal_moves{};
  for (const Move move : generateMoves(pos)) {
    StateInfo st{};
    pos.makeMove(move, st);

    if (!pos.kingLeftInCheck()) {
      legal_moves++;
      const int score{-search(pos, ply + 1, depth - 1, -beta, -alpha,
        timer, time_limit, stop)};
      if (score > best) {
        best = score;
        if (score > alpha) {
          alpha = score;
        }
      }
      if (score >= beta) {
        pos.unmakeMove(move);
        return beta;
      }
    }

    pos.unmakeMove(move);
  }

  if (legal_moves == 0) {
    // checkmate or stalemate, favour mates in fewer plies
    return in_check ? -INF + ply : 0;
  }

  return best;
}

Move rootSearch(Position &pos, const int depth, const int time_limit) {
  const Timer timer{};
  bool stop{false};
  Move best_move{};

  for (int iter_depth = 1; iter_depth <= depth; iter_depth++) {
    Move iter_best_move{};
    int best_score{-INF};
    int alpha{-INF};

    for (const Move move : generateMoves(pos)) {
      StateInfo st{};
      pos.makeMove(move, st);

      if (!pos.kingLeftInCheck()) {
        const int score{-search(pos, 1, iter_depth - 1, -INF, -alpha,
          timer, time_limit, stop)};
        if (score > best_score) {
          best_score = score;
          if (score > alpha) {
            alpha = score;
          }
          iter_best_move = move;
        }
      }

      pos.unmakeMove(move);
    }

    if (stop) {
      if (best_move.raw() == 0) {
        best_move = iter_best_move;
      }
      break;
    }

    best_move = iter_best_move;
  }

  return best_move;
}
