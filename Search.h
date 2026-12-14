#pragma once
#include "Position.h"
 
int search(Position &pos, int depth, int alpha, int beta);
Move rootSearch(Position &pos, const int depth);
