
#pragma once

#include "board.h"
#include "movegen.h"

class Engine
{
public:
    static int evaluate(const Board& board);

    static Move findBestMove(
        Board& board,
        int milliseconds = 1000,
        int maxDepth = 32
    );
};
