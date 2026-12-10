#include "KnightPiece.hh"

using Student::KnightPiece;
using Student::ChessBoard;
using Student::ChessPiece;

KnightPiece::KnightPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column)
{
    type = Knight;
}

bool KnightPiece::canMoveToLocation(int toRow, int toColumn)
{
    if (!isValidDestination(toRow, toColumn)) {return false;}

    int rowDistance = toRow - row;
    int columnDistance = toColumn - column;
    if (rowDistance < 0) {rowDistance = -rowDistance;}
    if (columnDistance < 0) {columnDistance = -columnDistance;}

    return (rowDistance == 2 && columnDistance == 1) ||
           (rowDistance == 1 && columnDistance == 2);
}

const char* KnightPiece::toString()
{
    if (color == White) {return "\u2658";}
    return "\u265E";
}
