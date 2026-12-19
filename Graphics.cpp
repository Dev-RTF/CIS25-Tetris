#include <iostream>
#include "Graphics.h"

using namespace std;

Graphics::Graphics() {
    // fill board
    for (int r = 0; r < board.size(); r++) {
        for (int c = 0; c < board[r].size(); c++) {
            board[r][c] = " "; // █
        }
    }

    // fill canvas
    for (int r = 0; r < canvas.size(); r++) {
        for (int c = 0; c < canvas[r].size(); c++) {
            
            if (r == (canvas.size() - canvas.size()) && c == (canvas.size() - canvas.size())) {
                canvas[r][c] = "┌";
            }
            
            else if (r == 0 && c == canvas[0].size() - 1) {
                canvas[r][c] = "┐";
            }

            else if (r == canvas.size() - 1 && c == canvas[0].size() - canvas[0].size()) {
                canvas[r][c] = "└";
            }

            else if (r == canvas.size() - 1 && c == canvas[0].size() - 1) {
                canvas[r][c] = "┘";
            }

            else if (r == (canvas.size() - canvas.size()) || r == canvas.size() - 1) {
                canvas[r][c] = "─";
            }
            
            else if (c == canvas[0].size() - canvas[0].size() || c == canvas[0].size() - 1) {
                canvas[r][c] = "│";
            }
            else {
                canvas[r][c] = " ";
            }
        }
    }
}

void Graphics::updateCanvas() {
    // Keep the canvas synchronized with the board, including moving and settled pieces.
    for (int r = 0; r < board.size(); r++) {
        for (int c = 0; c < board[r].size(); c++) {
            canvas[r + 1][c + 1] = board[r][c];
        }
    }
}

void Graphics::cleanPieceResidue(int pieceX, int pieceY, int dimensionX, int dimensionY) {
    // handle top residue
    for (int c = pieceX; c < (pieceX + dimensionX); c++) {
        if (canvas[pieceY][c] == "▓") {
            canvas[pieceY][c] = " ";
        }
    }

    // handle side residue
    for (int r = pieceY; r < pieceY + dimensionY; r++) {
        if (canvas[r][pieceX] == "▓") {
            canvas[r][pieceX] = " ";
        }

        if (canvas[r][pieceX + dimensionX] == "▓") {
            canvas[r][pieceX + dimensionX] = " ";
        }
    }
}

void Graphics::drawCanvas() {

    string currentDisplay;
    currentDisplay += "\033[H"; // this escape code ensures that the current canvas replaces the old canvas instead of printing below it
    
    for (int r = 0; r < canvas.size(); r++) {
        for (int c = 0; c < canvas[r].size(); c++) {
            currentDisplay += canvas[r][c];

        }
        currentDisplay += "\n";
    }

    cout << currentDisplay; // print the updated everything
}

// feature 3
bool Graphics::replacePiece(const vector<vector<string>>& piece, int pieceX, int pieceY) {
    auto updatedBoard = board;
    for (auto& row : updatedBoard) {
        for (string& cell : row) {
            if (cell == "▓") {
                cell = " ";
            }
        }
    }

    for (int r = 0; r < static_cast<int>(piece.size()); r++) {
        for (int c = 0; c < static_cast<int>(piece[r].size()); c++) {
            if (piece[r][c] != "▓") {
                continue;
            }

            const int boardY = pieceY + r;
            const int boardX = pieceX + c;
            if (boardY < 0 || boardY >= static_cast<int>(updatedBoard.size()) ||
                boardX < 0 || boardX >= static_cast<int>(updatedBoard[0].size()) ||
                updatedBoard[boardY][boardX] == "█") {
                return false;
            }
            updatedBoard[boardY][boardX] = "▓";
        }
    }

    board = updatedBoard;
    return true;
}

array<array<string, Graphics::BoardWidth>, Graphics::BoardHeight>& Graphics::getBoard() { return board; }

void Graphics::setBoard(array<array<string, BoardWidth>, BoardHeight>& newBoard) {
    board = newBoard;
}

/*

void Graphics::drawCanvas() {
    
    a totally blank canvas uses these ┌ ┐└ ┘ ─ │ and looks something like this:
    
    ┌────────────────────────────────────────────────┐
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    │                                                │
    └────────────────────────────────────────────────┘
    
    
    
    
    
    for (int r = 0; r < canvas.size(); r++) {
        for (int c = 0; c < canvas[r].size(); c++) {
            cout << canvas[r][c];

        }
        cout << endl;
    }
}

*/