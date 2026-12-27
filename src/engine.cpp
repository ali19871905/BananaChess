
#include "engine.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <limits>

namespace
{
    using Clock = std::chrono::steady_clock;

    Clock::time_point deadline;
    bool stopped = false;
    long long nodes = 0;

    bool timeExpired()
    {
        if (Clock::now() >= deadline)
        {
            stopped = true;
            return true;
        }

        return false;
    }

    int pieceValue(char p)
    {
        switch (std::tolower(static_cast<unsigned char>(p)))
        {
            case 'p': return 100;
            case 'n': return 320;
            case 'b': return 330;
            case 'r': return 500;
            case 'q': return 900;
            case 'k': return 20000;
        }

        return 0;
    }

    int negamax(Board& board, int depth, int alpha, int beta, int ply)
    {
        nodes++;

        if (timeExpired())
            return 0;

        if (depth <= 0)
            return Engine::evaluate(board);

        auto moves = MoveGenerator::generate(board);

        if (moves.empty())
        {
            if (board.isInCheck(board.whiteToMove))
                return -100000 + ply;

            return 0;
        }

        int best = -1000000;

        for (const Move& move : moves)
        {
            if (timeExpired())
                break;

            Board copy = board;
            MoveGenerator::makeMove(copy, move);

            int score = -negamax(
                copy,
                depth - 1,
                -beta,
                -alpha,
                ply + 1
            );

            if (stopped)
                return 0;

            best = std::max(best, score);
            alpha = std::max(alpha, score);

            if (alpha >= beta)
                break;
        }

        return best;
    }
}

int Engine::evaluate(const Board& board)
{
    int score = 0;

    for (int i = 0; i < 64; i++)
    {
        char p = board.squares[i];

        if (p == '.')
            continue;

        int value = pieceValue(p);
        bool white = std::isupper(
            static_cast<unsigned char>(p));

        int row = i / 8;
        int col = i % 8;

        // Basic piece-square bonus
        int centerDistance =
            std::abs(3 - row) + std::abs(3 - col);

        int bonus = 0;

        if (std::tolower(static_cast<unsigned char>(p)) == 'p')
            bonus = (white ? 6 - row : row - 1) * 5;

        if (std::tolower(static_cast<unsigned char>(p)) == 'n' ||
            std::tolower(static_cast<unsigned char>(p)) == 'b')
            bonus = (6 - centerDistance) * 4;

        score += white ? value + bonus : -(value + bonus);
    }

    return board.whiteToMove ? score : -score;
}

Move Engine::findBestMove(Board& board, int milliseconds, int maxDepth)
{
    auto moves = MoveGenerator::generate(board);

    if (moves.empty())
        return {-1, -1, 0};

    if (milliseconds < 1)
        milliseconds = 1;

    deadline = Clock::now() +
        std::chrono::milliseconds(milliseconds);

    stopped = false;
    nodes = 0;

    Move bestMove = moves[0];

    for (int depth = 1; depth <= maxDepth; depth++)
    {
        if (timeExpired())
            break;

        int bestScore = -1000000;
        Move iterationBest = bestMove;

        for (const Move& move : moves)
        {
            if (timeExpired())
                break;

            Board copy = board;
            MoveGenerator::makeMove(copy, move);

            int score = -negamax(
                copy,
                depth - 1,
                -1000000,
                1000000,
                1
            );

            if (stopped)
                break;

            if (score > bestScore)
            {
                bestScore = score;
                iterationBest = move;
            }
        }

        if (stopped)
            break;

        bestMove = iterationBest;
    }

    return bestMove;
}
