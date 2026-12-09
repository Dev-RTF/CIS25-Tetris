#include "Game.h"
#include "Graphics.h"
#include "Piece.h"
#include "Player.h"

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
    int choice = 1;
    piece.resetAttributes();
    piece.setPiece(choice); 
    /* TODO: Decide who calls the randomizer.
    Keep in mind that main should only create new individual pieces (I mean setting new ones) if
    1) A piece's position has been confirmed (falling into place)
    2) If that happens, pieceIsPresent is set to false
    In main:
    if pieceIsPresent is false:
        pickNextPiece();
    
    in THIS function:
        int choice = randomizer(0, 3); // 0 to 3 inclusive
        setPiece(choice);

    TODO 2: Reconsider the role of the Player class. Perhaps Game should own it.
    */

    return choice;
}

bool Game::fall() {
    return true;
}

bool Game::isGameRunning() { return isRunning; }
bool Game::isPiecePresent() { return pieceIsPresent; }
Graphics& Game::getGraphics() { return graphics; }
