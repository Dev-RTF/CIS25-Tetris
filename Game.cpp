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
    
    addPieceToCanvas();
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
    bool canFall = true; // TODO: Get Game to handle this later...
    if (!canFall) {
        return false;
    }
    
    array<array<string, 50>, 40> board = graphics.getBoard();

    // move each row down starting from the bottom
    for (int i = board.size() - 1; i > 0; i--) {
        board[i] = board[i - 1];
        board[i - 1].fill(" ");
    }

    piece.changePosY(1);
    graphics.setBoard(board);
    
    return true;
}

// used only to add a piece to the canvas
void Game::addPieceToCanvas() {
    vector<vector<string>> pieceToDraw = piece.getCurrentPiece();
    int posX = piece.getPosX();
    int posY = piece.getPosY();

    // get graphics
    array<array<string, 50>, 40> board = graphics.getBoard();
    
    // update the board
    for (int r = posY; r < (posY + pieceToDraw.size()); r++) {
        
        for (int c = posX; c < (posX + pieceToDraw[0].size()); c++) {

            board[r][c] = pieceToDraw[r - posY][c - posX];
        }
    }

    graphics.setBoard(board);
}

bool Game::isGameRunning() { return isRunning; }
bool Game::isPiecePresent() { return pieceIsPresent; }
Graphics& Game::getGraphics() { return graphics; }
Piece& Game::getPiece() { return piece; }