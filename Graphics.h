#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <array>
#include <string>
#include <vector>
using namespace std;

// This class handles the game's graphics. So far, I'm expecting to use a 2D array since this is a terminal-based game.

class Graphics {
    public:
        static constexpr int BoardWidth = 30;
        static constexpr int BoardHeight = 24;

    private:
        array<array<string, BoardWidth + 2>, BoardHeight + 2> canvas;
        array<array<string, BoardWidth>, BoardHeight> board;
        
    public:
        // print out the current board
        Graphics();
        void updateCanvas(); // updates board to be added onto canvas upon call of drawCanvas
        
        // removes previous parts of falling pieces, given a piece's current dimensions and position
        void cleanPieceResidue(int pieceX, int pieceY, int dimensionX, int dimensionY);
        void drawCanvas();

        bool replacePiece(const vector<vector<string>>& piece, int pieceX, int pieceY);
        array<array<string, BoardWidth>, BoardHeight>& getBoard();
        void setBoard(array<array<string, BoardWidth>, BoardHeight>& newBoard);
        
};

#endif