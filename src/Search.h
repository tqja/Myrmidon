#pragma once
#include "Position.h"
#include "types.h"

int search(Position &pos, int ply, int depth, int alpha, int beta,
           const Timer &timer, double time_limit, bool& stop);
Move rootSearch(Position &pos, int depth, int time_limit);
