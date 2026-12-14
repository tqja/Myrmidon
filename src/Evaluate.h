#pragma once

#include "Position.h"

int evaluate(const Position &pos);
int calculateMobility(const Position &pos, Colour colour);

constexpr std::array<int, PIECE_TYPE_NB> point_values{ 100, 350, 350, 525, 1000, 10000 };
constexpr int mobility_weight{100};
