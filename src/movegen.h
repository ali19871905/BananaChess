
#pragma once

#include "board.h"
#include <vector>

struct Move
{
    int from;
    int to;
    char promotion = 0;
};

class MoveGenerator
{
public:
    static std::vector<Move> generate(Board& board);
    static std::vector<Move> generatePseudo(Board& board);
    static void makeMove(Board& board, const Move& move);
};
