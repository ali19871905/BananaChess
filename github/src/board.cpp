
#include "board.h"

#include <iostream>
#include <sstream>
#include <cctype>

Board::Board()
{
    reset();
}

void Board::reset()
{
    const std::string position =
        "rnbqkbnr"
        "pppppppp"
        "........"
        "........"
        "........"
        "........"
        "PPPPPPPP"
        "RNBQKBNR";

    for (int i = 0; i < 64; i++)
        squares[i] = position[i];

    whiteToMove = true;
    castling = 15;
    enPassant = -1;
    halfmove = 0;
    fullmove = 1;
}

int Board::parseSquare(const std::string& square) const
{
    if (square.length() != 2)
        return -1;

    int file = square[0] - 'a';
    int rank = square[1] - '1';

    if (file < 0 || file > 7 || rank < 0 || rank > 7)
        return -1;

    return (7 - rank) * 8 + file;
}

std::string Board::squareName(int index) const
{
    if (index < 0 || index >= 64)
        return "";

    std::string result = "a1";

    result[0] = 'a' + index % 8;
    result[1] = '8' - index / 8;

    return result;
}

void Board::print()
{
    std::cout << "\n";

    for (int row = 0; row < 8; row++)
    {
        std::cout << 8 - row << " ";

        for (int col = 0; col < 8; col++)
            std::cout << squares[row * 8 + col] << " ";

        std::cout << "\n";
    }

    std::cout << "  a b c d e f g h\n";
    std::cout << (whiteToMove ? "White" : "Black")
              << " to move\n\n";
}

bool Board::isSquareAttacked(int square, bool byWhite) const
{
    int row = square / 8;
    int col = square % 8;

    int pawnRow = row + (byWhite ? 1 : -1);

    if (pawnRow >= 0 && pawnRow < 8)
    {
        for (int dc : {-1, 1})
        {
            int c = col + dc;

            if (c < 0 || c >= 8)
                continue;

            char p = squares[pawnRow * 8 + c];

            if (p == (byWhite ? 'P' : 'p'))
                return true;
        }
    }

    const int knightMoves[8][2] =
    {
        {-2,-1}, {-2,1}, {-1,-2}, {-1,2},
        {1,-2}, {1,2}, {2,-1}, {2,1}
    };

    for (const auto& m : knightMoves)
    {
        int r = row + m[0];
        int c = col + m[1];

        if (r < 0 || r >= 8 || c < 0 || c >= 8)
            continue;

        if (squares[r * 8 + c] == (byWhite ? 'N' : 'n'))
            return true;
    }

    for (int dr = -1; dr <= 1; dr++)
    {
        for (int dc = -1; dc <= 1; dc++)
        {
            if (dr == 0 && dc == 0)
                continue;

            int r = row + dr;
            int c = col + dc;

            if (r < 0 || r >= 8 || c < 0 || c >= 8)
                continue;

            if (squares[r * 8 + c] == (byWhite ? 'K' : 'k'))
                return true;
        }
    }

    const int directions[8][2] =
    {
        {-1,0}, {1,0}, {0,-1}, {0,1},
        {-1,-1}, {-1,1}, {1,-1}, {1,1}
    };

    for (int d = 0; d < 8; d++)
    {
        int r = row + directions[d][0];
        int c = col + directions[d][1];

        int distance = 1;

        while (r >= 0 && r < 8 && c >= 0 && c < 8)
        {
            char p = squares[r * 8 + c];

            if (p != '.')
            {
                bool white = std::isupper(
                    static_cast<unsigned char>(p));

                if (white == byWhite)
                {
                    char type = std::tolower(
                        static_cast<unsigned char>(p));

                    if (type == 'q' ||
                        (distance == 1 && type == 'k') ||
                        (d < 4 && type == 'r') ||
                        (d >= 4 && type == 'b'))
                        return true;
                }

                break;
            }

            r += directions[d][0];
            c += directions[d][1];
            distance++;
        }
    }

    return false;
}

bool Board::isInCheck(bool white) const
{
    char king = white ? 'K' : 'k';

    for (int i = 0; i < 64; i++)
    {
        if (squares[i] == king)
            return isSquareAttacked(i, !white);
    }

    return true;
}

bool Board::loadFEN(const std::string& fen)
{
    std::istringstream input(fen);

    std::string placement;
    std::string active;
    std::string castle;
    std::string ep;

    int half = 0;
    int full = 1;

    if (!(input >> placement >> active >> castle >> ep))
        return false;

    input >> half >> full;

    char temp[64];
    int index = 0;

    for (char c : placement)
    {
        if (c == '/')
            continue;

        if (c >= '1' && c <= '8')
        {
            int count = c - '0';

            for (int i = 0; i < count; i++)
            {
                if (index >= 64)
                    return false;

                temp[index++] = '.';
            }
        }
        else if (std::string("pnbrqkPNBRQK").find(c)
                 != std::string::npos)
        {
            if (index >= 64)
                return false;

            temp[index++] = c;
        }
        else
        {
            return false;
        }
    }

    if (index != 64 || (active != "w" && active != "b"))
        return false;

    for (int i = 0; i < 64; i++)
        squares[i] = temp[i];

    whiteToMove = active == "w";
    castling = 0;

    if (castle.find('K') != std::string::npos) castling |= 1;
    if (castle.find('Q') != std::string::npos) castling |= 2;
    if (castle.find('k') != std::string::npos) castling |= 4;
    if (castle.find('q') != std::string::npos) castling |= 8;

    enPassant = ep == "-" ? -1 : parseSquare(ep);

    halfmove = half;
    fullmove = full;

    return true;
}

std::string Board::getFEN() const
{
    std::string result;

    for (int row = 0; row < 8; row++)
    {
        int empty = 0;

        for (int col = 0; col < 8; col++)
        {
            char p = squares[row * 8 + col];

            if (p == '.')
            {
                empty++;
            }
            else
            {
                if (empty)
                {
                    result += char('0' + empty);
                    empty = 0;
                }

                result += p;
            }
        }

        if (empty)
            result += char('0' + empty);

        if (row != 7)
            result += '/';
    }

    result += whiteToMove ? " w " : " b ";

    if (castling == 0)
        result += "-";
    else
    {
        if (castling & 1) result += "K";
        if (castling & 2) result += "Q";
        if (castling & 4) result += "k";
        if (castling & 8) result += "q";
    }

    result += " ";

    result += enPassant == -1 ? "-" : squareName(enPassant);

    result += " " + std::to_string(halfmove);
    result += " " + std::to_string(fullmove);

    return result;
}
