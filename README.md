# C++ Chess

A simple chess project written in C++17, using inheritance and virtual methods to define how each piece moves.

## Features

- Pawn, rook, bishop, knight, queen, and king movement
- Configurable board dimensions
- Move validation, blocked paths, and captures
- Alternating turns, with White moving first
- Detection of pieces under attack
- Rejection of moves that leave your king in check
- Castling with move history and king safety checks
- En passant captures on the immediately following turn
- Automatic pawn promotion to a queen
- Board scoring based on material and legal moves
- Finding the highest score available after one legal move

## Build and run

Requires a C++17 compiler and Make.

```sh
make custom_tests
./chess
```

On Windows with MinGW:

```powershell
mingw32-make custom_tests
.\chess.exe
```

The current `main.cc` creates a sample board and exits. The `ChessBoard` class provides methods to create pieces, validate and execute moves, and check whether a piece is under attack.
