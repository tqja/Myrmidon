#include "Evaluate.h"
#include "Attacks.h"
#include "Position.h"
#include "types.h"

int evaluate(const Position &pos) {
  int material_score{};
  for (PieceType pt = {}; pt < PIECE_TYPE_NB; ++pt) {
    const int point_value{point_values[pt]};
    const int white_count{std::__popcount(pos.getPieces(pt, WHITE))};
    const int black_count{std::__popcount(pos.getPieces(pt, BLACK))};

    material_score += point_value * (white_count - black_count);
  }

  const int mobility{calculateMobility(pos, WHITE) - calculateMobility(pos, BLACK)};

  return (material_score + mobility) * (pos.getSide() == WHITE ? 1 : -1);
}

int calculateMobility(const Position &pos, const Colour colour) {
  Bitboard pawns{pos.getPieces(PAWN, colour)};
  Bitboard knights{pos.getPieces(KNIGHT, colour)};
  Bitboard bishops{pos.getPieces(BISHOP, colour)};
  Bitboard rooks{pos.getPieces(ROOK, colour)};
  Bitboard queens{pos.getPieces(QUEEN, colour)};
  Bitboard king{pos.getPieces(KING, colour)};
  const Bitboard occupancy{pos.getPieces()};
  const Bitboard ally_occ{pos.getPieces(colour)};
  const Bitboard enemy_occ{pos.getPieces(opposite(colour))};

  int mobility_score{};

  while (pawns) {
    const Square sq{popLsb(pawns)};
    const Bitboard attacks{Attacks::pawn_attacks[colour][sq] & enemy_occ};
    const Bitboard pushes{1ULL << sq << NORTH & ~occupancy |
                          1ULL << sq << NORTH << NORTH & ~occupancy};

    mobility_score += std::__popcount(attacks | pushes);
  }

  while (knights) {
    const Square sq(popLsb(knights));
    mobility_score += std::__popcount(Attacks::knight_attacks[sq] & ~ally_occ);
  };

  while (bishops) {
    const Square sq{popLsb(bishops)};
    mobility_score +=
        std::__popcount(Attacks::bishop_attacks(sq, occupancy) & ~ally_occ);
  }

  while (rooks) {
    const Square sq{popLsb(rooks)};
    mobility_score +=
        std::__popcount(Attacks::rook_attacks(sq, occupancy) & ~ally_occ);
  }

  while (queens) {
    const Square sq{popLsb(queens)};
    mobility_score +=
        std::__popcount(Attacks::queen_attacks(sq, occupancy) & ~ally_occ);
  }

  const Square sq{popLsb(king)};
  mobility_score += std::__popcount(Attacks::king_attacks[sq] & ~ally_occ);

  return mobility_score * mobility_weight;
}
