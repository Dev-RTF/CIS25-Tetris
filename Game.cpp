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
    
    addPieceToBoard();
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
    pieceIsPresent = true;

    return choice;
}

bool Game::fall() {
    array<array<string, 50>, 40> board = graphics.getBoard();
    vector<vector<string>> currentPiece = piece.getCurrentPiece();
    int posX = piece.getPosX();
    int posY = piece.getPosY();
    bool canFall = true;

    for (int r = 0; r < static_cast<int>(currentPiece.size()) && canFall; r++) {
        for (int c = 0; c < static_cast<int>(currentPiece[r].size()); c++) {
            if (currentPiece[r][c] != "▓") {
                continue;
            }

            int targetY = posY + r + 1;
            int targetX = posX + c;
            if (targetY >= static_cast<int>(board.size()) ||
                targetX < 0 || targetX >= static_cast<int>(board[0].size())) {
                canFall = false;
                break;
            }
            if (targetY >= 0 && board[targetY][targetX] == "█") {
                canFall = false;
                break;
            }
        }
    }

    if (!canFall) {
        return false;
    }

    for (int r = 0; r < static_cast<int>(currentPiece.size()); r++) {
        for (int c = 0; c < static_cast<int>(currentPiece[r].size()); c++) {
            if (currentPiece[r][c] == "▓") {
                int boardY = posY + r;
                if (boardY >= 0 && boardY < static_cast<int>(board.size())) {
                    board[boardY][posX + c] = " ";
                }
            }
        }
    }

    piece.changePosY(1);
    for (int r = 0; r < static_cast<int>(currentPiece.size()); r++) {
        for (int c = 0; c < static_cast<int>(currentPiece[r].size()); c++) {
            if (currentPiece[r][c] == "▓") {
                int boardY = posY + r + 1;
                if (boardY >= 0 && boardY < static_cast<int>(board.size())) {
                    board[boardY][posX + c] = "▓";
                }
            }
        }
    }

    graphics.setBoard(board);
    
    return true;
}

void Game::settlePiece() {
    array<array<string, 50>, 40> board = graphics.getBoard();
    vector<vector<string>> currentPiece = piece.getCurrentPiece();
    int posX = piece.getPosX();
    int posY = piece.getPosY();

    for (int r = 0; r < static_cast<int>(currentPiece.size()); r++) {
        for (int c = 0; c < static_cast<int>(currentPiece[r].size()); c++) {
            if (currentPiece[r][c] == "▓") {
                int boardY = posY + r;
                if (boardY >= 0 && boardY < static_cast<int>(board.size())) {
                    board[boardY][posX + c] = "█";
                }
            }
        }
    }

    graphics.setBoard(board);
    pieceIsPresent = false;
}

bool Game::checkTop() {
    const array<array<string, 50>, 40>& board = graphics.getBoard();
    for (const string& cell : board.front()) {
        if (cell == "█") {
            return false;
        }
    }

    return true;
}

// used only to add a piece to the board
void Game::addPieceToBoard() {
    vector<vector<string>> pieceToDraw = piece.getCurrentPiece();
    int posX = piece.getPosX();
    int posY = piece.getPosY();

    // get graphics
    array<array<string, 50>, 40> board = graphics.getBoard();
    
    // update the board
    for (int r = 0; r < static_cast<int>(pieceToDraw.size()); r++) {
        
        for (int c = 0; c < static_cast<int>(pieceToDraw[r].size()); c++) {
            if (pieceToDraw[r][c] == "▓") {
                int boardY = posY + r;
                int boardX = posX + c;
                if (boardY >= 0 && boardY < static_cast<int>(board.size()) &&
                    boardX >= 0 && boardX < static_cast<int>(board[0].size())) {
                    board[boardY][boardX] = "▓";
                }
            }
        }
    }

    graphics.setBoard(board);
}

bool Game::isGameRunning() { return isRunning; }
bool Game::isPiecePresent() { return pieceIsPresent; }
Graphics& Game::getGraphics() { return graphics; }
Piece& Game::getPiece() { return piece; }