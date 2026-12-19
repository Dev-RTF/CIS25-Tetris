#ifndef GAME_H
#define GAME_H

#include "Graphics.h"
#include "Piece.h"
#include "Player.h"

// This class controls the game's moving parts (graphics & the one moving piece), settings, 
// and general data about it (like the player's score).

class Game {
    private:
        int dropSpeed; // The milliseconds waited before a piece starts falling again
        int originalDropSpeed; // Used to force-set pieces in handleInput()
        bool isRunning;
        bool pieceIsPresent; // is there a piece on the board that can be interacted with?

        Graphics graphics;
        Piece piece;
        Player player;
        
    public:
        Game(int speed, int firstPiece);
        
        void run();
        void stop();
        int pickNextPiece();
        
        // makes whatever is on the board "fall" one character down
        bool fall();
        void settlePiece();
        bool checkTop();

        void addPieceToBoard();
        void setDropSpeed(int speed);
        
        void handleInput(char key);
        int clearRow();

        // getters
        bool isGameRunning();
        bool isPiecePresent();
        Piece& getPiece();
        Graphics& getGraphics();
        Player& getPlayer();
        int getDropSpeed();
        
};

#endif