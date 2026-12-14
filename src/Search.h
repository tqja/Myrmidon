#pragma once
#include "Position.h"

int search(Position &pos, int ply, int depth, int alpha, int beta);
Move rootSearch(Position &pos, int depth, int time_limit);
