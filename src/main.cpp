#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "board.h"
#include "engine.h"
#include "movegen.h"

std::string moveToUCI(const Board& board, const Move& move)
{
    if (move.from < 0 || move.to < 0)
        return "0000";

    std::string result =
        board.squareName(move.from) +
        board.squareName(move.to);

    if (move.promotion)
        result += static_cast<char>(
            std::tolower(static_cast<unsigned char>(move.promotion)));

    return result;
}
extern "C"
{
    const char* banana_best_move(const char* fen, int moveTime)
    {
        static std::string result;

        Board board;

        if (!fen || !board.loadFEN(fen))
        {
            result = "0000";
            return result.c_str();
        }

        if (moveTime < 100)
            moveTime = 100;

        if (moveTime > 10000)
            moveTime = 10000;

        Move best = Engine::findBestMove(
            board,
            moveTime,
            32
        );

        result = moveToUCI(board, best);

        return result.c_str();
    }
}
bool applyUCIMove(Board& board, const std::string& text)
{
    if (text.length() < 4)
        return false;

    int from = board.parseSquare(text.substr(0, 2));
    int to = board.parseSquare(text.substr(2, 2));

    if (from < 0 || to < 0)
        return false;

    char promotion = 0;

    if (text.length() >= 5)
    {
        promotion = text[4];

        if (board.whiteToMove)
            promotion = std::toupper(
                static_cast<unsigned char>(promotion));
        else
            promotion = std::tolower(
                static_cast<unsigned char>(promotion));
    }

    auto moves = MoveGenerator::generate(board);

    for (const Move& move : moves)
    {
        if (move.from == from &&
            move.to == to &&
            move.promotion == promotion)
        {
            MoveGenerator::makeMove(board, move);
            return true;
        }
    }

    return false;
}

void handlePosition(Board& board, std::istringstream& input)
{
    std::string type;
    input >> type;

    if (type == "startpos")
    {
        board.reset();
    }
    else if (type == "fen")
    {
        std::string fen;
        std::string token;

        while (input >> token && token != "moves")
        {
            if (!fen.empty())
                fen += " ";

            fen += token;
        }

        if (!board.loadFEN(fen))
        {
            std::cout << "info string Invalid FEN\n";
            return;
        }

        if (token != "moves")
            return;

        while (input >> token)
        {
            if (!applyUCIMove(board, token))
            {
                std::cout << "info string Invalid move: "
                          << token << "\n";
                break;
            }
        }

        return;
    }
    else
    {
        return;
    }

    std::string token;

    if (input >> token && token == "moves")
    {
        while (input >> token)
        {
            if (!applyUCIMove(board, token))
            {
                std::cout << "info string Invalid move: "
                          << token << "\n";
                break;
            }
        }
    }
}

void handleGo(Board& board, std::istringstream& input)
{
    int moveTime = 1000;
    int depth = 32;

    std::string token;

    while (input >> token)
    {
        if (token == "movetime")
            input >> moveTime;
        else if (token == "depth")
            input >> depth;
        else if (token == "infinite")
            moveTime = 60000;
    }

    Move best = Engine::findBestMove(
        board,
        moveTime,
        depth
    );

    std::cout << "bestmove "
              << moveToUCI(board, best)
              << std::endl;
}

int main()
{
    Board board;

    std::string line;

    while (std::getline(std::cin, line))
    {
        std::istringstream input(line);

        std::string command;
        input >> command;

        if (command == "uci")
        {
            std::cout << "id name BananaChess 0.2.0\n";
            std::cout << "id author Ali\n";
            std::cout << "uciok" << std::endl;
        }
        else if (command == "isready")
        {
            std::cout << "readyok" << std::endl;
        }
        else if (command == "ucinewgame")
        {
            board.reset();
        }
        else if (command == "position")
        {
            handlePosition(board, input);
        }
        else if (command == "go")
        {
            handleGo(board, input);
        }
        else if (command == "d")
        {
            board.print();
            std::cout << "FEN: " << board.getFEN() << std::endl;
        }
        else if (command == "quit")
        {
            break;
        }
    }

    return 0;
}
