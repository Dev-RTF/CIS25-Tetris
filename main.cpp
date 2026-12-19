#include <iostream>
#include <mutex>
#include <queue>
#include <thread> // for std::this_thread::sleep_for
#include <chrono> // for std::chrono::seconds

#include "Game.h"

using namespace std;

namespace {
    mutex inputMutex;
    queue<char> pendingInputs;
}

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

    game.run();
    cout << "\033[?25l"; // hide the cursor

    // feature 3
    thread inputThread([] {
        char input;
        while (cin >> input) {
            lock_guard<mutex> lock(inputMutex);
            pendingInputs.push(input);
        }
    });
    inputThread.detach();
    
    // cout << "\n\nA to move LEFT, D to move RIGHT, W to ROTATE, S to SET, Q to QUIT (press Enter)\n";
    for (int i = 0; i < 10; i++) { cout << "\n"; }
    // main game loop
    while (game.isGameRunning()) {
        {
            lock_guard<mutex> lock(inputMutex); // feature 3
            while (!pendingInputs.empty()) {
                game.handleInput(pendingInputs.front());
                pendingInputs.pop();
            }
        }

        if (!game.isGameRunning()) {
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(game.getDropSpeed()));
        
        if (!game.fall()) {
            game.settlePiece();
            game.getPlayer().addPoints(game.clearRow() * 100); // add points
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
        cout << "\nA to move LEFT, D to move RIGHT, W to ROTATE, S to SET, Q to QUIT (press Enter)";
    }

    cout << "\033[?25h"; // unhide the cursor
    
    for (int i = 0; i < 10; i++) { cout << "\n"; }

    cout << "\n----- GAME OVER! -----\n";
    cout << "\nGame Results for " << game.getPlayer().getName() << endl;
    cout << "Score: " << game.getPlayer().getScore() << endl;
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
    -canvas : array<array<string, 40>, 32>
    -board : array<array<string, 38>, 30>

    +Graphics()
    +updateCanvas() void
    +cleanPieceResidue(pieceX : int, pieceY : int, dimensionX : int, dimensionY : int) void
    +drawCanvas() void
    +getBoard() array<array<string, 38>, 30>&
    +setBoard(newBoard : array<array<string, 38>, 30>&) void
}

Game --> "1" Graphics
Game --> "1" Piece
Game --> "1" Player
*/