#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <array>
#include <string>
using namespace std;

// This class handles the game's graphics. So far, I'm expecting to use a 2D array since this is a terminal-based game.

class Graphics {
    private:
        array<array<string, 52>, 42> canvas;
        array<array<string, 50>, 40> board;
        
    public:
        // print out the current board
        Graphics();
        void updateCanvas(); // updates board to be added onto canvas upon call of drawCanvas
        
        // removes previous parts of falling pieces, given a piece's current dimensions and position
        void cleanPieceResidue(int pieceX, int pieceY, int dimensionX, int dimensionY);
        void drawCanvas();

        array<array<string, 50>, 40>& getBoard();
        void setBoard(array<array<string, 50>, 40>& newBoard);
        
};

#endif