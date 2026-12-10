#include "ChessBoard.hh"
#include "PawnPiece.hh"
#include "RookPiece.hh"
#include "BishopPiece.hh"
#include "KingPiece.hh"
#include "KnightPiece.hh"
#include "QueenPiece.hh"

using Student::ChessBoard;
using Student::ChessPiece;
using Student::PawnPiece;
using Student::RookPiece;
using Student::BishopPiece;
using Student::KingPiece;
using Student::KnightPiece;
using Student::QueenPiece;

ChessBoard::ChessBoard(int numRow, int numCol)
{
    numRows = numRow;
    numCols = numCol;
    board = std::vector<std::vector<ChessPiece*>>(numRows,
            std::vector<ChessPiece*>(numCols, nullptr));
}

ChessBoard::~ChessBoard()
{
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            delete board.at(row).at(column);
        }
    }
}

void ChessBoard::createChessPiece(Color col, Type ty, int startRow, int startColumn)
{
    if (startRow < 0 || startRow >= numRows || startColumn < 0 || startColumn >= numCols)
    {
        return;
    }

    ChessPiece* piece = nullptr;

    switch (ty)
    {
        case Pawn:
            piece = new PawnPiece(*this, col, startRow, startColumn);
            break;
        case Rook:
            piece = new RookPiece(*this, col, startRow, startColumn);
            break;
        case Bishop:
            piece = new BishopPiece(*this, col, startRow, startColumn);
            break;
        case King:
            piece = new KingPiece(*this, col, startRow, startColumn);
            break;
        case Knight:
            piece = new KnightPiece(*this, col, startRow, startColumn);
            break;
        case Queen:
            piece = new QueenPiece(*this, col, startRow, startColumn);
            break;
        default:
            return;
    }

    if (startRow == enPassantRow && startColumn == enPassantColumn)
    {
        enPassantRow = -1;
        enPassantColumn = -1;
    }

    delete board.at(startRow).at(startColumn);
    board.at(startRow).at(startColumn) = piece;
}

bool ChessBoard::isValidMove(int fromRow, int fromColumn, int toRow, int toColumn)
{
    if (fromRow < 0 || fromRow >= numRows || fromColumn < 0 || fromColumn >= numCols ||
        toRow < 0 || toRow >= numRows || toColumn < 0 || toColumn >= numCols)
    {
        return false;
    }

    ChessPiece* piece = board.at(fromRow).at(fromColumn);
    if (piece == nullptr) {return false;}

    ChessPiece* rook = nullptr;
    int rookColumn = -1;
    int rookToColumn = -1;

    if (piece->getType() == King && fromRow == toRow &&
        (toColumn - fromColumn == 2 || toColumn - fromColumn == -2))
    {
        if (piece->hasMoved() || isPieceUnderThreat(fromRow, fromColumn)) {return false;}

        int direction = 1;
        if (toColumn < fromColumn) {direction = -1;}
        rookToColumn = fromColumn + direction;
        rookColumn = fromColumn + direction;

        while (rookColumn >= 0 && rookColumn < numCols &&
               board.at(fromRow).at(rookColumn) == nullptr)
        {
            rookColumn += direction;
        }

        if (rookColumn < 0 || rookColumn >= numCols ||
            (rookColumn - toColumn) * direction <= 0)
        {
            return false;
        }

        rook = board.at(fromRow).at(rookColumn);
        if (rook->getType() != Rook || rook->getColor() != piece->getColor() || rook->hasMoved())
        {
            return false;
        }

        board.at(fromRow).at(fromColumn) = nullptr;
        board.at(fromRow).at(rookToColumn) = piece;
        piece->setPosition(fromRow, rookToColumn);
        bool threatened = isPieceUnderThreat(fromRow, rookToColumn);
        board.at(fromRow).at(rookToColumn) = nullptr;
        board.at(fromRow).at(fromColumn) = piece;
        piece->setPosition(fromRow, fromColumn);

        if (threatened) {return false;}
    }
    else if (!piece->canMoveToLocation(toRow, toColumn)) {return false;}

    int captureRow = toRow;
    if (piece->getType() == Pawn && fromColumn != toColumn &&
        board.at(toRow).at(toColumn) == nullptr)
    {
        captureRow = fromRow;
    }

    ChessPiece* captured = board.at(captureRow).at(toColumn);
    board.at(captureRow).at(toColumn) = nullptr;
    board.at(toRow).at(toColumn) = piece;
    board.at(fromRow).at(fromColumn) = nullptr;
    piece->setPosition(toRow, toColumn);

    if (rook != nullptr)
    {
        board.at(fromRow).at(rookColumn) = nullptr;
        board.at(fromRow).at(rookToColumn) = rook;
        rook->setPosition(fromRow, rookToColumn);
    }

    bool valid = true;

    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            ChessPiece* king = board.at(row).at(column);
            if (king != nullptr && king->getColor() == piece->getColor() &&
                king->getType() == King && isPieceUnderThreat(row, column))
            {
                valid = false;
            }
        }
    }

    board.at(fromRow).at(fromColumn) = piece;
    board.at(toRow).at(toColumn) = nullptr;
    board.at(captureRow).at(toColumn) = captured;
    piece->setPosition(fromRow, fromColumn);

    if (rook != nullptr)
    {
        board.at(fromRow).at(rookToColumn) = nullptr;
        board.at(fromRow).at(rookColumn) = rook;
        rook->setPosition(fromRow, rookColumn);
    }

    return valid;
}

bool ChessBoard::movePiece(int fromRow, int fromColumn, int toRow, int toColumn)
{
    if (!isValidMove(fromRow, fromColumn, toRow, toColumn)) {return false;}

    ChessPiece* piece = board.at(fromRow).at(fromColumn);
    if (piece->getColor() != turn) {return false;}

    if (piece->getType() == King && fromRow == toRow &&
        (toColumn - fromColumn == 2 || toColumn - fromColumn == -2))
    {
        int direction = 1;
        if (toColumn < fromColumn) {direction = -1;}
        int rookColumn = toColumn + direction;
        while (board.at(fromRow).at(rookColumn) == nullptr) {rookColumn += direction;}

        ChessPiece* rook = board.at(fromRow).at(rookColumn);
        board.at(fromRow).at(fromColumn + direction) = rook;
        board.at(fromRow).at(rookColumn) = nullptr;
        rook->setPosition(fromRow, fromColumn + direction);
        rook->setMoved(true);
    }

    int captureRow = toRow;
    if (piece->getType() == Pawn && fromColumn != toColumn &&
        board.at(toRow).at(toColumn) == nullptr)
    {
        captureRow = fromRow;
    }

    delete board.at(captureRow).at(toColumn);
    board.at(captureRow).at(toColumn) = nullptr;
    board.at(toRow).at(toColumn) = piece;
    board.at(fromRow).at(fromColumn) = nullptr;
    piece->setPosition(toRow, toColumn);

    piece->setMoved(true);

    enPassantRow = -1;
    enPassantColumn = -1;
    if (piece->getType() == Pawn && (toRow - fromRow == 2 || toRow - fromRow == -2))
    {
        enPassantRow = toRow;
        enPassantColumn = toColumn;
    }

    if (piece->getType() == Pawn &&
        ((piece->getColor() == White && toRow == 0) ||
         (piece->getColor() == Black && toRow == numRows - 1)))
    {
        createChessPiece(piece->getColor(), Queen, toRow, toColumn);
        board.at(toRow).at(toColumn)->setMoved(true);
    }

    if (turn == White) {turn = Black;}
    else {turn = White;}

    return true;
}

bool ChessBoard::canEnPassant(int fromRow, int fromColumn, int toRow, int toColumn)
{
    if (fromRow < 0 || fromRow >= numRows || fromColumn < 0 || fromColumn >= numCols ||
        toRow < 0 || toRow >= numRows || toColumn < 0 || toColumn >= numCols)
    {
        return false;
    }

    ChessPiece* piece = board.at(fromRow).at(fromColumn);
    if (piece == nullptr || piece->getType() != Pawn) {return false;}

    int direction = 1;
    if (piece->getColor() == White) {direction = -1;}

    if (toRow != fromRow + direction ||
        (toColumn != fromColumn - 1 && toColumn != fromColumn + 1) ||
        enPassantRow != fromRow || enPassantColumn != toColumn ||
        board.at(toRow).at(toColumn) != nullptr)
    {
        return false;
    }

    ChessPiece* captured = board.at(enPassantRow).at(enPassantColumn);
    return captured != nullptr && captured->getType() == Pawn &&
           captured->getColor() != piece->getColor();
}

bool ChessBoard::isPieceUnderThreat(int row, int column)
{
    if (row < 0 || row >= numRows || column < 0 || column >= numCols) {return false;}

    ChessPiece* piece = board.at(row).at(column);
    if (piece == nullptr) {return false;}

    for (int currRow = 0; currRow < numRows; currRow++)
    {
        for (int currColumn = 0; currColumn < numCols; currColumn++)
        {
            ChessPiece* opponent = board.at(currRow).at(currColumn);
            if (opponent != nullptr && opponent->getColor() != piece->getColor() &&
                opponent->canMoveToLocation(row, column))
            {
                return true;
            }
        }
    }

    return false;
}

std::ostringstream ChessBoard::displayBoard()
{
    std::ostringstream outputString;
    // top scale
    outputString << "  ";
    for (int i = 0; i < numCols; i++){
        outputString << i << " ";
    }
    outputString << std::endl << "  ";
    // top border
    for (int i = 0; i < numCols; i++){
        outputString << "– ";
    }
    outputString << std::endl;

    for (int row = 0; row < numRows; row++){
        outputString << row << "|";
        for (int column = 0; column < numCols; column++){
            ChessPiece* piece = board.at(row).at(column);
            outputString << (piece == nullptr ? " " : piece->toString()) << " ";
        }
        outputString << "|" << std::endl;
    }

    // bottom border
    outputString << "  ";
    for (int i = 0; i < numCols; i++){
        outputString << "– ";
    }
    outputString << std::endl << std::endl;

    return outputString;
}
