#ifndef GAME_H
#define GAME_H

#include "Graphics.h"
#include "Piece.h"
#include "Player.h"

// This class controls the game's moving parts (graphics & the one moving piece), settings, and general data about it.
// It is ultimately controlled by a Player
// Association.

// forward declarations
class Graphics;
class Piece;
class Player;

class Game {
    private:
        int highestScore;
        int dropSpeed; // have this class somehow be connected to Piece class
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

        void drawPieceToCanvas();
        
        
        bool setDropSpeed();

        // getters
        bool isGameRunning();
        bool isPiecePresent();
        Piece& getPiece();
        Graphics& getGraphics();
        Player& getPlayer();
        int getHighestScore();
        int getDropSpeed();
        
        
};

#endif