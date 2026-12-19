#include "Piece.h"
#include "Graphics.h"
#include <iostream>
#include <vector>
#include <utility> // for std::move
#include <algorithm> // for std::reverse

using namespace std;


// Static Functions

// transpose, swap, and reverse are used for rotating pieces

/*
This function is used along with swap() for rotating pieces clockwise.
Eventually, I want the program to be able to keep track of what "position" (direction) a piece is in
Also, transpose does NOT accept "jagged matrices", and I'll try to avoid creating them
*/
bool Piece::transpose(vector<vector<string>>& matrix) {
    
    if (matrix.empty()) {
        return false; 
    }
    
    int originalRows = matrix.size();
    int originalColumns = matrix[0].size();
    
    vector<vector<string>> transposed(originalColumns, vector<string>(originalRows, " "));
    
    for (int r = 0; r < originalRows; r++) {
        for (int c = 0; c < originalColumns; c++) {
            transposed[c][r] = matrix[r][c];
        }
    }
    
    matrix = move(transposed);
    return true;
}

bool Piece::swap(vector<vector<string>>& matrix) {
    
    if (matrix.empty() || matrix.size() < 2) {
        return false;
    }
    
    vector<string> temp = matrix[1];
    matrix[1] = matrix[0];
    matrix[0] = temp;
    
    return true;
}

bool Piece::reverse(vector<vector<string>>& matrix) {
    
    if (matrix.empty() || matrix.size() < 2) {
        return false;
    }
    
    for (int i = 0; i < matrix.size(); i++) {
        std::reverse(matrix[i].begin(), matrix[i].end());
    }
    
    return true;
}


// Public Functions

void Piece::resetAttributes() {
    direction = 0;
    currentPiece = pieces[currentType];
    dimensionY = static_cast<int>(currentPiece.size());
    dimensionX = static_cast<int>(currentPiece[0].size());
    posX = (Graphics::BoardWidth - dimensionX) / 2;
    posY = 0;
}

// Constructor
Piece::Piece(int firstPiece) {
    currentType = firstPiece;
    resetAttributes();
}

int Piece::setDimensionX(int x) {
    dimensionX = x;
    return x;
}

int Piece::setDimensionY(int y) {
    dimensionY = y;
    return y;
}

void Piece::setPiece(int type) {
    currentType = type;
    resetAttributes();
}

int Piece::changePosX(int amount) {
    posX += amount;
    return posX;   
}

int Piece::changePosY(int amount) {
    posY += amount;
    return posY;   
}

// feature 3
bool Piece::rotate() {
    if (currentType == 3) {
        return false;
    }

    vector<vector<string>> rotatedPiece = currentPiece;
    bool rotated;
    if (direction % 2 == 0) {
        rotated = swap(rotatedPiece) && transpose(rotatedPiece);
    } else {
        rotated = transpose(rotatedPiece) && reverse(rotatedPiece);
    }
    if (!rotated) {
        return false;
    }

    currentPiece = move(rotatedPiece);
    direction = (direction + 1) % 4;
    dimensionY = static_cast<int>(currentPiece.size());
    dimensionX = static_cast<int>(currentPiece[0].size());
    return true;
}

vector<vector<string>> Piece::getCurrentPiece() { return currentPiece; }
int Piece::getPosX() { return posX; }
int Piece::getPosY() { return posY; }
int Piece::getDimensionX() { return dimensionX; }
int Piece::getDimensionY() { return dimensionY; }
int Piece::getType() { return currentType; }











// // for testing purposes only
// void printGrid(vector<vector<string>>& matrix) {
//     for (int r = 0; r < matrix.size(); r++) {
//         for (int c = 0; c < matrix[r].size(); c++) {
//             cout << matrix[r][c];
//         }
//         cout << endl;
//     }
// }

// void test() {
//     vector<vector<string>> grid = {
//         {"X", "X", "X"},
//         {".", ".", "X"}
//     };

       // position 0
//     cout << "Original:\n";
//     printGrid(grid);
    
//     // position 1
//     swap(grid);
//     transpose(grid);
    
//     cout << "\ntranspose(swap(grid)):\n";
//     printGrid(grid);
    
//     // position 2
//     transpose(grid);    
//     reverse(grid);
    
//     cout << "\nreverse(transpose(transpose(swap(grid)))):\n";
//     printGrid(grid);
    
//     // position 3
//     swap(grid);
//     transpose(grid);
    
//     cout << "\ntranspose(swap(reverse(transpose(transpose(swap(grid)))))):\n";
//     printGrid(grid);

//     // position 4
//     transpose(grid);
//     reverse(grid);
//     cout << "\nreverse(transpose(transpose(swap(reverse(transpose(transpose(swap(grid)))))))):\n";
//     printGrid(grid);

//     // the pattern seems to be swap-transpose-transpose-reverse for every two rotations from the original position

//     /* ░ █ ▓ */
//     // ghost piece, settled piece, falling piece
// }