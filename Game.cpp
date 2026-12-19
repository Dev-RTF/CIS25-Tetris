#include "Game.h"
#include "Graphics.h"
#include "Piece.h"
#include "Player.h"

#include <cctype>
#include <random>

Game::Game(int speed, int firstPiece) : piece(firstPiece), pieceIsPresent(true) {
    speed += 300;
    if (speed < 300) {
        dropSpeed = 300;
    } else {
        dropSpeed = speed;
    }
    originalDropSpeed = dropSpeed;
    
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
    auto board = graphics.getBoard();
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
    auto board = graphics.getBoard();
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
    dropSpeed = originalDropSpeed;
}

bool Game::checkTop() {
    const auto& board = graphics.getBoard();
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
    auto board = graphics.getBoard();
    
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

// feature 3
void Game::handleInput(char key) {
    key = static_cast<char>(std::tolower(static_cast<unsigned char>(key))); // this is just unnecessary but whatever

    if (key == 'q') {
        this->stop();
    }

    if (key == 'w' && pieceIsPresent && piece.rotate()) {
        if (!graphics.replacePiece(piece.getCurrentPiece(), piece.getPosX(), piece.getPosY())) {
            piece.rotate();
            piece.rotate();
            piece.rotate();
        }
    }

    if (key == 's') {
        // force set a piece: turn dropSpeed down to a low millisecond amount, and then revert back to original speed
        // once the piece is settled
        originalDropSpeed = dropSpeed;
        dropSpeed = 1; // dropSpeed is set back to originalDropSpeed when settlePiece() is called
    }

    if ((key == 'a' || key == 'd') && pieceIsPresent) {
        const int movement = key == 'a' ? -1 : 1;
        piece.changePosX(movement);
        if (!graphics.replacePiece(piece.getCurrentPiece(), piece.getPosX(), piece.getPosY())) {
            piece.changePosX(-movement);
        }
    }

}

int Game::clearRow() {
    auto board = graphics.getBoard();
    int rowsCleared = 0;

    int row = static_cast<int>(board.size()) - 1;
    while (row >= 0) {
        bool isFull = true;
        for (const string& cell : board[row]) {
            if (cell != "█") { //██████████████████████
                isFull = false;
                break;
            }
        }

        if (!isFull) {
            row--;
            continue;
        }

        rowsCleared++;
        for (int rowAbove = row; rowAbove > 0; rowAbove--) {
            board[rowAbove] = board[rowAbove - 1];
        }
        for (string& cell : board[0]) {
            cell = " ";
        }
    }

    graphics.setBoard(board);
    return rowsCleared;
}

bool Game::isGameRunning() { return isRunning; }
bool Game::isPiecePresent() { return pieceIsPresent; }
int Game::getDropSpeed() { return dropSpeed; }
Graphics& Game::getGraphics() { return graphics; }
Piece& Game::getPiece() { return piece; }
Player& Game::getPlayer() { return player; }
