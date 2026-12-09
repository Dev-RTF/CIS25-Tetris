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
    
    // testing
    game.getGraphics().drawCanvas();
    
    // game.drawPieceToCanvas(); // segmentation fault, core dumped 
    
    game.getGraphics().updateCanvas();
    game.getGraphics().drawCanvas(); 


    // int i = 1;
    
    // while (game.isGameRunning()) {
        
    //     game.getGraphics().drawCanvas();
        
    //     if (game.isPiecePresent() == 0) {
    //         game.pickNextPiece();
    //     }

    //     std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
    //     game.fall();
    //     game.getGraphics().updateCanvas();
        
        
        
        
    //     // cout << i << endl;
    //     i++;
    //     if (i > 20) { game.stop(); }
    // }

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
    -type : string
    -direction : char
    -posX : int
    -posY : int
    +rotate(key : char) bool
    +place() void
    +getPosX() int
    +getPosY() int
}

class Game {
    -highestScore : int
    -dropSpeed : int
    -pieces : array<array<array<string, x>, y>, z>
    +getHighestScore() int
    +getDropSpeed() int
    +setDropSpeed() bool
}

class Graphics {
    -board : array<array<string, 50>, 50>
    -canvas : array<array<string, 52>, 52>

    
    +Graphics()
    +updateCanvas() void
    +drawCanvas() void
}

Game --> "1" Graphics
Game --> "1" Piece
Game --> "1" Player
*/