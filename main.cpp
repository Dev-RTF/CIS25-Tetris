#include <iostream>
#include <vector>
#include <thread> // for std::this_thread::sleep_for
#include <chrono> // for std::chrono::seconds

#include "Graphics.h"
#include "Game.h"

using namespace std;

int main() {
    int dropSpeed;
    string name;

    cout << "----- TETRIS -----\n";
    cout << "Enter your player name: ";
    cin >> name;
    cout << "Enter drop speed: ";
    cin >> dropSpeed;

    Game game(dropSpeed, 0);
    game.getPlayer().setName(name);

    cout << "\033[?25l"; // hide the cursor
    game.run();

    // main game loop
    while (game.isGameRunning()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(game.getDropSpeed()));
        
        if (!game.fall()) {
            game.settlePiece();
            if (!game.checkTop()) {
                game.stop();
            }
        }

        // isPiecePresent() is false when a piece has landed, making it so that you can't interact it anymore.
        if (!game.isPiecePresent() && game.isGameRunning()) {
            game.pickNextPiece();
            game.addPieceToBoard();
        }

        game.getGraphics().updateCanvas();
        game.getGraphics().drawCanvas();
    }

    cout << "\033[?25h"; // unhide the cursor
    
    cout << "\n----- GAME OVER! -----\n";
    cout << "\nGame Results for " << game.getPlayer().getName() << endl;
    cout << "Score: " << game.getPlayer().getScore();
    return 0;
}


/*
Consider putting Graphics in Game, or giving Graphics a Game pointer so that Game's data can be used in Graphics (dropSpeed, etc.)
Figure out the relationship between Player and Game.

Current Mermaid diagram:


classDiagram

class Player {
    -score: int
    -name : string
    
    +addPoints(points : int) bool
    +getScore() int
    +setName(name : string)
    +getName() string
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
    +settlePiece() void
    +checkTop() bool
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