#include "QueenPiece.hh"
#include "ChessBoard.hh"

using Student::QueenPiece;
using Student::ChessBoard;
using Student::ChessPiece;

QueenPiece::QueenPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column)
{
    type = Queen;
}

bool QueenPiece::canMoveToLocation(int toRow, int toColumn)
{
    if (!isValidDestination(toRow, toColumn)) {return false;}

    int rowDistance = toRow - row;
    int columnDistance = toColumn - column;
    if (rowDistance < 0) {rowDistance = -rowDistance;}
    if (columnDistance < 0) {columnDistance = -columnDistance;}

    if (toRow != row && toColumn != column && rowDistance != columnDistance) {return false;}

    int rowStep = 0;
    int columnStep = 0;
    if (toRow > row) {rowStep = 1;}
    else if (toRow < row) {rowStep = -1;}
    if (toColumn > column) {columnStep = 1;}
    else if (toColumn < column) {columnStep = -1;}

    int currRow = row + rowStep;
    int currColumn = column + columnStep;

    while (currRow != toRow || currColumn != toColumn)
    {
        if (board.getPiece(currRow, currColumn) != nullptr) {return false;}
        currRow += rowStep;
        currColumn += columnStep;
    }

    return true;
}

const char* QueenPiece::toString()
{
    if (color == White) {return "\u2655";}
    return "\u265B";
}
