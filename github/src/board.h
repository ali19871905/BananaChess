
#pragma once

#include <string>

class Board
{
public:
    char squares[64];
    bool whiteToMove;

    int castling;
    int enPassant;
    int halfmove;
    int fullmove;

    Board();

    void reset();
    void print();

    int parseSquare(const std::string& square) const;
    std::string squareName(int index) const;

    bool loadFEN(const std::string& fen);
    std::string getFEN() const;

    bool isSquareAttacked(int square, bool byWhite) const;
    bool isInCheck(bool white) const;
};
