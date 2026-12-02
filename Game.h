#ifndef GAME_H
#define GAME_H

// This class controls the game's moving parts (graphics & the one moving piece), settings, and general data about it.
// It is ultimately controlled by a Player
// Association.

// forward declarations
class Graphics;
class Piece;

class Game {
    private:
        int highestScore;
        int dropSpeed; // have this class somehow be connected to Piece class
    public:
        Game();
        int getHighestScore();
        int getDropSpeed();
        bool setDropSpeed();
        
        // random picks a Piece from a list of Pieces
        Piece* pickPiece();

        // makes whatever is on the board "fall" one character down
        bool fall();
};

#endif