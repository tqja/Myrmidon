#include "perft.h"
#include <gtest/gtest.h>
#include <string>

static const std::string startpos{ "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1" };
static const std::string kiwipete{ "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1" };
static const std::string position3{ "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1" };
static const std::string position4{ "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1" };
static const std::string position4mirrored{ "r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1" };
static const std::string position5{ "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8" };
static const std::string position6{ "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10" };

TEST(Perft, StartposDepth1) {
  EXPECT_EQ(perft(startpos, 1), 20);
}
TEST(Perft, StartposDepth2) {
  EXPECT_EQ(perft(startpos, 2), 400);
}
TEST(Perft, StartposDepth3) {
  EXPECT_EQ(perft(startpos, 3), 8902);
}

TEST(Perft, StartposDepth4) {
  EXPECT_EQ(perft(startpos, 4), 197281);
}

TEST(Perft, StartposDepth5) {
  EXPECT_EQ(perft(startpos, 5), 4865609);
}

TEST(Perft, KiwipeteDepth1) {
  EXPECT_EQ(perft(kiwipete, 1), 48);
}

TEST(Perft, KiwipeteDepth2) {
  EXPECT_EQ(perft(kiwipete, 2), 2039);
}

TEST(Perft, KiwipeteDepth3) {
  EXPECT_EQ(perft(kiwipete, 3), 97862);
}

TEST(Perft, KiwipeteDepth4) {
  EXPECT_EQ(perft(kiwipete, 4), 4085603);
}

TEST(Perft, Position3Depth1) {
  EXPECT_EQ(perft(position3, 1), 14);
}

TEST(Perft, Position3Depth2) {
  EXPECT_EQ(perft(position3, 2), 191);
}

TEST(Perft, Position3Depth3) {
  EXPECT_EQ(perft(position3, 3), 2812);
}

TEST(Perft, Position3Depth4) {
  EXPECT_EQ(perft(position3, 4), 43238);
}

TEST(Perft, Position3Depth5) {
  EXPECT_EQ(perft(position3, 5), 674624);
}

TEST(Perft, Position4Depth1) {
  EXPECT_EQ(perft(position4, 1), 6);
}

TEST(Perft, Position4Depth2) {
  EXPECT_EQ(perft(position4, 2), 264);
}

TEST(Perft, Position4Depth3) {
  EXPECT_EQ(perft(position4, 3), 9467);
}

TEST(Perft, Position4Depth4) {
  EXPECT_EQ(perft(position4, 4), 422333);
}

TEST(Perft, Position4MirroredDepth1) {
  EXPECT_EQ(perft(position4mirrored, 1), 6);
}

TEST(Perft, Position4MirroredDepth2) {
  EXPECT_EQ(perft(position4mirrored, 2), 264);
}

TEST(Perft, Position4MirroredDepth3) {
  EXPECT_EQ(perft(position4mirrored, 3), 9467);
}

TEST(Perft, Position4MirroredDepth4) {
  EXPECT_EQ(perft(position4mirrored, 4), 422333);
}

TEST(Perft, Position5Depth1) {
  EXPECT_EQ(perft(position5, 1), 44);
}

TEST(Perft, Position5Depth2) {
  EXPECT_EQ(perft(position5, 2), 1486);
}

TEST(Perft, Position5Depth3) {
  EXPECT_EQ(perft(position5, 3), 62379);
}

TEST(Perft, Position5Depth4) {
  EXPECT_EQ(perft(position5, 4), 2103487);
}

TEST(Perft, Position6Depth1) {
  EXPECT_EQ(perft(position6, 1), 46);
}

TEST(Perft, Position6Depth2) {
  EXPECT_EQ(perft(position6, 2), 2079);
}

TEST(Perft, Position6Depth3) {
  EXPECT_EQ(perft(position6, 3), 89890);
}

TEST(Perft, Position6Depth4) {
  EXPECT_EQ(perft(position6, 4), 3894594);
}
