#include <iostream>
#include <vector>
#include <thread> // for std::this_thread::sleep_for
#include <chrono> // for std::chrono::seconds

#include "Graphics.h"
#include "Game.h"

using namespace std;

int main() {
    
    Game game(1, 0);

    cout << "\033[?25l"; // hide the cursor
    game.run();

    // main game loop
    int i = 1;
    
    while (game.isGameRunning()) {
        
        game.getGraphics().drawCanvas();
        
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        if (!game.fall()) {
            game.settlePiece();
        }

        // clean the canvas after falling
        game.getGraphics().cleanPieceResidue(
            game.getPiece().getPosX(),
            game.getPiece().getPosY(),
            game.getPiece().getDimensionX(),
            game.getPiece().getDimensionY()
        );

        game.getGraphics().updateCanvas();
        
        // isPiecePresent() is false when a piece has landed, making it so that you can't interact it anymore.
        if (!(game.isPiecePresent())) {
            game.pickNextPiece();
            game.addPieceToBoard();
        }

        // cout << i << endl;
        i++;
        if (i > 20) { game.stop(); }
    }

    cout << "\033[?25h"; // unhide the cursor
    cout << "Done" << endl;
    return 0;
}


/*
Consider putting Graphics in Game, or giving Graphics a Game pointer so that Game's data can be used in Graphics (dropSpeed, etc.)
Figure out the relationship between Player and Game.

Current Mermaid diagram:


classDiagram

class Player {
    -score: int
    
    +addPoints(points : int) bool
    +getScore() int
}

class Piece {
    -pieces : vector<vector<vector<string>>>
    -currentPiece : vector<vector<string>>
    -currentType : int
    -direction : int
    -posX : int
    -posY : int
    -dimensionX : int
    -dimensionY : int
    -static transpose(matrix : vector<vector<string>>&) bool
    -static swap(matrix : vector<vector<string>>&) bool
    -static reverse(matrix : vector<vector<string>>&) bool

    +Piece(firstPiece : int)
    +rotate(key : char) bool
    +place() void
    +getPosX() int
    +getPosY() int
    +getDimensionX() int
    +getDimensionY() int
    +changePosX(amount : int) int
    +changePosY(amount : int) int
    +setDimensionX(x : int) int
    +setDimensionY(y : int) int
    +setPiece(type : int) void
    +resetAttributes() void
    +getCurrentPiece() vector<vector<string>>
}

class Game {
    -highestScore : int
    -dropSpeed : int
    -isRunning : bool
    -pieceIsPresent : bool
    -graphics : Graphics
    -piece : Piece
    -player : Player

    +Game(speed : int, firstPiece : int)
    +run() void
    +stop() void
    +pickNextPiece() int
    +fall() bool
    +addPieceToBoard() void
    +setDropSpeed() bool
    +isGameRunning() bool
    +isPiecePresent() bool
    +getPiece() Piece&
    +getGraphics() Graphics&
    +getPlayer() Player&
    +getHighestScore() int
    +getDropSpeed() int
    

}

class Graphics {
    -canvas : array<array<string, 52>, 42>
    -board : array<array<string, 50>, 40>

    +Graphics()
    +updateCanvas() void
    +cleanPieceResidue(pieceX : int, pieceY : int, dimensionX : int, dimensionY : int) void
    +drawCanvas() void
    +getBoard() array<array<string, 50>, 40>&
    +setBoard(newBoard : array<array<string, 50>, 40>&) void
}

Game --> "1" Graphics
Game --> "1" Piece
Game --> "1" Player
*/