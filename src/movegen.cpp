
#include "movegen.h"

#include <cctype>
#include <cmath>

void MoveGenerator::makeMove(Board& board, const Move& move)
{
    int from = move.from;
    int to = move.to;

    char piece = board.squares[from];
    char captured = board.squares[to];

    int oldEnPassant = board.enPassant;

    board.halfmove++;

    if (std::tolower(static_cast<unsigned char>(piece)) == 'p' ||
        captured != '.')
        board.halfmove = 0;

    board.enPassant = -1;

    // En passant
    if (std::tolower(static_cast<unsigned char>(piece)) == 'p' &&
        to == oldEnPassant)
    {
        board.squares[to + (board.whiteToMove ? 8 : -8)] = '.';
    }

    // Castling
    if (piece == 'K' && from == 60 && to == 62)
    {
        board.squares[63] = '.';
        board.squares[61] = 'R';
    }
    else if (piece == 'K' && from == 60 && to == 58)
    {
        board.squares[56] = '.';
        board.squares[59] = 'R';
    }
    else if (piece == 'k' && from == 4 && to == 6)
    {
        board.squares[7] = '.';
        board.squares[5] = 'r';
    }
    else if (piece == 'k' && from == 4 && to == 2)
    {
        board.squares[0] = '.';
        board.squares[3] = 'r';
    }

    // Castling rights
    if (piece == 'K') board.castling &= ~3;
    if (piece == 'k') board.castling &= ~12;

    if (from == 63 || to == 63) board.castling &= ~1;
    if (from == 56 || to == 56) board.castling &= ~2;
    if (from == 7 || to == 7) board.castling &= ~4;
    if (from == 0 || to == 0) board.castling &= ~8;

    // Move piece
    board.squares[from] = '.';

    if (move.promotion)
        piece = move.promotion;

    board.squares[to] = piece;

    // Pawn double move
    if (std::tolower(static_cast<unsigned char>(piece)) == 'p' &&
        std::abs(to - from) == 16)
    {
        board.enPassant = (from + to) / 2;
    }

    if (!board.whiteToMove)
        board.fullmove++;

    board.whiteToMove = !board.whiteToMove;
}

std::vector<Move> MoveGenerator::generatePseudo(Board& board)
{
    std::vector<Move> moves;

    const int knightMoves[8][2] =
    {
        {-2,-1}, {-2,1}, {-1,-2}, {-1,2},
        {1,-2}, {1,2}, {2,-1}, {2,1}
    };

    const int directions[8][2] =
    {
        {-1,0}, {1,0}, {0,-1}, {0,1},
        {-1,-1}, {-1,1}, {1,-1}, {1,1}
    };

    for (int from = 0; from < 64; from++)
    {
        char piece = board.squares[from];

        if (piece == '.')
            continue;

        bool white = std::isupper(
            static_cast<unsigned char>(piece));

        if (white != board.whiteToMove)
            continue;

        char type = std::tolower(
            static_cast<unsigned char>(piece));

        int row = from / 8;
        int col = from % 8;

        auto add = [&](int to, char promotion = 0)
        {
            if (to < 0 || to >= 64)
                return;

            char target = board.squares[to];

            if (target != '.')
            {
                bool targetWhite = std::isupper(
                    static_cast<unsigned char>(target));

                if (targetWhite == white ||
                    std::tolower(static_cast<unsigned char>(target)) == 'k')
                    return;
            }

            moves.push_back({from, to, promotion});
        };

        if (type == 'p')
        {
            int direction = white ? -1 : 1;
            int nextRow = row + direction;

            if (nextRow >= 0 && nextRow < 8)
            {
                int forward = nextRow * 8 + col;

                if (board.squares[forward] == '.')
                {
                    if (nextRow == 0 || nextRow == 7)
                    {
                        for (char p : (white ? std::string("QRBN")
                                             : std::string("qrbn")))
                            moves.push_back({from, forward, p});
                    }
                    else
                    {
                        add(forward);
                    }

                    int startRow = white ? 6 : 1;
                    int doubleRow = row + direction * 2;

                    if (row == startRow &&
                        board.squares[doubleRow * 8 + col] == '.')
                        add(doubleRow * 8 + col);
                }

                for (int dc : {-1, 1})
                {
                    int c = col + dc;

                    if (c < 0 || c >= 8)
                        continue;

                    int to = nextRow * 8 + c;
                    char target = board.squares[to];

                    bool enemy = target != '.' &&
                        std::isupper(static_cast<unsigned char>(target)) != white;

                    bool ep = to == board.enPassant;

                    if (enemy || ep)
                    {
                        if (nextRow == 0 || nextRow == 7)
                        {
                            for (char p : (white ? std::string("QRBN")
                                                 : std::string("qrbn")))
                                moves.push_back({from, to, p});
                        }
                        else
                        {
                            moves.push_back({from, to, 0});
                        }
                    }
                }
            }
        }
        else if (type == 'n')
        {
            for (const auto& m : knightMoves)
            {
                int r = row + m[0];
                int c = col + m[1];

                if (r >= 0 && r < 8 && c >= 0 && c < 8)
                    add(r * 8 + c);
            }
        }
        else if (type == 'k')
        {
            for (int dr = -1; dr <= 1; dr++)
            {
                for (int dc = -1; dc <= 1; dc++)
                {
                    if (dr == 0 && dc == 0)
                        continue;

                    int r = row + dr;
                    int c = col + dc;

                    if (r >= 0 && r < 8 && c >= 0 && c < 8)
                        add(r * 8 + c);
                }
            }

            // White castling
            if (white && from == 60 &&
                !board.isInCheck(true))
            {
                if ((board.castling & 1) &&
                    board.squares[61] == '.' &&
                    board.squares[62] == '.' &&
                    board.squares[63] == 'R' &&
                    !board.isSquareAttacked(61, false) &&
                    !board.isSquareAttacked(62, false))
                    moves.push_back({60, 62, 0});

                if ((board.castling & 2) &&
                    board.squares[59] == '.' &&
                    board.squares[58] == '.' &&
                    board.squares[57] == '.' &&
                    board.squares[56] == 'R' &&
                    !board.isSquareAttacked(59, false) &&
                    !board.isSquareAttacked(58, false))
                    moves.push_back({60, 58, 0});
            }

            // Black castling
            if (!white && from == 4 &&
                !board.isInCheck(false))
            {
                if ((board.castling & 4) &&
                    board.squares[5] == '.' &&
                    board.squares[6] == '.' &&
                    board.squares[7] == 'r' &&
                    !board.isSquareAttacked(5, true) &&
                    !board.isSquareAttacked(6, true))
                    moves.push_back({4, 6, 0});

                if ((board.castling & 8) &&
                    board.squares[3] == '.' &&
                    board.squares[2] == '.' &&
                    board.squares[1] == '.' &&
                    board.squares[0] == 'r' &&
                    !board.isSquareAttacked(3, true) &&
                    !board.isSquareAttacked(2, true))
                    moves.push_back({4, 2, 0});
            }
        }
        else
        {
            int start = type == 'b' ? 4 : 0;
            int end = type == 'r' ? 4 : 8;

            for (int d = start; d < end; d++)
            {
                int r = row + directions[d][0];
                int c = col + directions[d][1];

                while (r >= 0 && r < 8 && c >= 0 && c < 8)
                {
                    int to = r * 8 + c;
                    char target = board.squares[to];

                    if (target == '.')
                    {
                        moves.push_back({from, to, 0});
                    }
                    else
                    {
                        bool targetWhite = std::isupper(
                            static_cast<unsigned char>(target));

                        if (targetWhite != white &&
                            std::tolower(static_cast<unsigned char>(target)) != 'k')
                            moves.push_back({from, to, 0});

                        break;
                    }

                    r += directions[d][0];
                    c += directions[d][1];
                }
            }
        }
    }

    return moves;
}

std::vector<Move> MoveGenerator::generate(Board& board)
{
    std::vector<Move> legal;
    auto pseudo = generatePseudo(board);

    bool movingSide = board.whiteToMove;

    for (const Move& move : pseudo)
    {
        Board copy = board;
        makeMove(copy, move);

        if (!copy.isInCheck(movingSide))
            legal.push_back(move);
    }

    return legal;
}
