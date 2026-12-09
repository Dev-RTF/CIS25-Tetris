#include "Game.h"
#include "Graphics.h"
#include "Piece.h"
#include "Player.h"

#include <random>

Game::Game(int speed, int firstPiece) : piece(firstPiece), pieceIsPresent(true) {
    if (speed < 1) {
        dropSpeed = 1;
    } else {
        dropSpeed = speed;
    }
}

void Game::run() {
    isRunning = true;
}

void Game::stop() {
    isRunning = false;
}

int Game::pickNextPiece() {
    random_device randomDevice; // getting a seed from hardware
    mt19937 gen(randomDevice()); // putting it in as the seed for a Mersenne Twister generator
    uniform_int_distribution<int> distribution(0, 3); // set the range [0, 3] inclusive
    // so apparently this transforms the output of the Mersenne Twister generator

    int choice = distribution(gen); // get the random number

    piece.resetAttributes();
    piece.setPiece(choice);

    return choice;
}

bool Game::fall() {
    bool canFall = true; // TODO: Game will handle this later...
    if (!canFall) {
        return false;
    }
    
    array<array<string, 50>, 50> board = graphics.getBoard();

    // move each row down starting from the bottom
    for (int i = board.size() - 1; i > 0; i--) {
        board[i] = board[i - 1];
    }

    // set first row to be just space
    board[0].fill(" ");

    graphics.setBoard(board);
    
    return true;
}

// used only to add a piece to the canvas
void Game::drawPieceToCanvas() {
    vector<vector<string>> pieceToDraw = piece.getCurrentPiece();
    int posX = piece.getPosX();
    int posY = piece.getPosY();

    // get graphics
    array<array<string, 50>, 50> board = graphics.getBoard();
    
    // update the board
    for (int r = posY; r < (r + pieceToDraw.size()); r++) {
        int r_Piece = 0; // iterator for pieceToDraw
        for (int c = posX; c < (c + pieceToDraw[0].size()); c++) {
            int c_Piece = 0; // another iterator for pieceToDraw
            board[r][c] = pieceToDraw[r_Piece][c_Piece];
            c_Piece++;
        }
        r_Piece++;
    }

    graphics.setBoard(board);
}

bool Game::isGameRunning() { return isRunning; }
bool Game::isPiecePresent() { return pieceIsPresent; }
Graphics& Game::getGraphics() { return graphics; }