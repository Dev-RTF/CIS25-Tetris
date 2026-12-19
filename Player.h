#ifndef PLAYER_H
#define PLAYER_H

#include <string>

// This class handles a player's score. So far, the only functionality here is adding to it.

class Player {
    private:
        int score;
        std::string name;
    public:
        Player();
        void addPoints(int points);
        int getScore();
        void setName(std::string name);
        std::string getName();
};

#endif