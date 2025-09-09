#include <iostream>
#include <fstream>
#include <string>
#include "logic.h"

using std::cout, std::endl, std::cerr, std::ifstream, std::string;

/**
 * TODO: Student implement this function
 * Load representation of the dungeon level from file into the 2D map.
 * Calls createMap to allocate the 2D array.
 * @param   fileName    File name of dungeon level.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @param   player      Player object by reference to set starting position.
 * @return  pointer to 2D dynamic array representation of dungeon map with player's location., or nullptr if loading fails for any reason
 * @updates  maxRow, maxCol, player
 */
char** loadLevel(const string& fileName, int& maxRow, int& maxCol, Player& player) {
    try{
        bool hasDoor = false;
        ifstream lvlIn;
        lvlIn.open(fileName);
        if(!lvlIn.is_open()){
            //cerr << "fail open" << endl;
            return nullptr;
        }
        lvlIn >> maxRow;
        lvlIn >> maxCol;
        lvlIn >> player.row;
        lvlIn >> player.col;
        if(maxRow <= 0 || maxCol <= 0 || player.row < 0 || player.col < 0 || player.row >= maxRow || player.col >= maxCol){
            //cerr << "fail bounds" << endl;
            return nullptr;
        }
        char test = ' ';
        char** level = createMap(maxRow,maxCol);
        for(int r = 0; r < maxRow; r++){
            for(int c = 0; c < maxCol; c++){
                lvlIn >> test;
                if(test == TILE_DOOR || test == TILE_EXIT){
                    hasDoor = true;
                }
                else if(!(test == TILE_AMULET || test == TILE_MONSTER || test == TILE_OPEN || test == TILE_PILLAR || test == TILE_TREASURE || test == TILE_DOOR || test == TILE_EXIT) || test == TILE_PLAYER){
                    //cerr << "fail bad tile" << endl;
                    return nullptr;
                }
                level[r][c] = test;
                if(lvlIn.eof() && r != maxRow -1 && c != maxCol -1){
                    //cerr << "fail early end" << endl;
                    return nullptr;
                }
            }
            
        }
        if(level[player.row][player.col] != TILE_OPEN){
            //cerr << "fail occupied" << endl;
            return nullptr;
        }
        
        if(!lvlIn.good()){
            //cerr << "fail bad" << endl;
            return nullptr;
        }
        test = ' ';
        lvlIn >> test;
        if(test != ' '){
            //cerr << "fail excess data :" << test << ":" << endl;
            return nullptr;
        }
        level[player.row][player.col] = TILE_PLAYER;
        lvlIn.close();
        if(hasDoor){
            return level;
        }
        //cerr << "fail no door" << endl;
        return nullptr;
    }
    catch(...){
        //cerr << "fail exception" << endl;
        return nullptr;
    }
}

/**
 * TODO: Student implement this function
 * Translate the character direction input by the user into row or column change.
 * That is, updates the nextRow or nextCol according to the player's movement direction.
 * @param   input       Character input by the user which translates to a direction.
 * @param   nextRow     Player's next row on the dungeon map (up/down).
 * @param   nextCol     Player's next column on dungeon map (left/right).
 * @updates  nextRow, nextCol
 */
void getDirection(char input, int& nextRow, int& nextCol) {
    if(input == MOVE_UP){
        nextRow--;
    }
    else if(input == MOVE_DOWN){
        nextRow++;
    }
    else if(input == MOVE_LEFT){
        nextCol--;
    }
    else if(input == MOVE_RIGHT){
        nextCol++;
    }
}

/**
 * TODO: [suggested] Student implement this function
 * Allocate the 2D map array.
 * Initialize each cell to TILE_OPEN.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @return  2D map array for the dungeon level, holds char type.
 */
char** createMap(int maxRow, int maxCol) {
    char** level = new char*[maxRow];
    for(int r = 0; r < maxRow; r++){
        level[r] = new char[maxCol];
        for(int c = 0; c < maxCol; c++){
            level[r][c] = TILE_OPEN;
        }
    }
    return level;
}

/**
 * TODO: Student implement this function
 * Deallocates the 2D map array.
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @return None
 * @update map, maxRow
 */
void deleteMap(char**& map, int& maxRow) {
    if(map != nullptr && maxRow > 0){
        for(int r = 0; r < maxRow; r++){
            if(map[r] != nullptr){
                delete[] map[r];
            }
        }
        delete[] map;
        
    }
    map = nullptr;
    maxRow = 0;
}

/**
 * TODO: Student implement this function
 * Resize the 2D map by doubling both dimensions.
 * Copy the current map contents to the right, diagonal down, and below.
 * Do not duplicate the player, and remember to avoid memory leaks!
 * You can use the STATUS constants defined in logic.h to help!
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height), to be doubled.
 * @param   maxCol      Number of columns in the dungeon table (aka width), to be doubled.
 * @return  pointer to a dynamically-allocated 2D array (map) that has twice as many columns and rows in size.
 * @update maxRow, maxCol
 */
char** resizeMap(char** map, int& maxRow, int& maxCol) {
    if(map == nullptr || maxRow <= 0 || maxCol <= 0){
        return nullptr;
    }
    char** newMap = new char*[maxRow*2];
    char copyTile;
    int r,c;
    for(r = 0; r < maxRow; r++){
        newMap[r] = new char[maxCol*2];
        newMap[r+maxRow] = new char[maxCol*2];
        for(c = 0; c < maxCol; c++){
            copyTile = map[r][c];
            newMap[r][c] = copyTile;
            if(copyTile == TILE_PLAYER){
                copyTile = TILE_OPEN;
            }
            newMap[r][c+maxCol] = copyTile;
            newMap[r+maxRow][c+maxCol] = copyTile;
            newMap[r+maxRow][c] = copyTile;
        }
    }
    r = maxRow;
    deleteMap(map,maxRow);
    maxRow = 2*r;
    maxCol*=2;
    return newMap;
}

/**
 * TODO: Student implement this function
 * Checks if the player can move in the specified direction and performs the move if so.
 * Cannot move out of bounds or onto TILE_PILLAR or TILE_MONSTER.
 * Cannot move onto TILE_EXIT without at least one treasure. 
 * If TILE_TREASURE, increment treasure by 1.
 * Remember to update the map tile that the player moves onto and return the appropriate status.
 * You can use the STATUS constants defined in logic.h to help!
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @param   player      Player object to by reference to see current location.
 * @param   nextRow     Player's next row on the dungeon map (up/down).
 * @param   nextCol     Player's next column on dungeon map (left/right).
 * @return  Player's movement status after updating player's position.
 * @update map contents, player
 */
int doPlayerMove(char** map, int maxRow, int maxCol, Player& player, int nextRow, int nextCol) {
    if(nextRow < 0){
        nextRow = 0;
    }
    else if(nextRow >= maxRow){
        nextRow = maxRow-1;
    }
    if(nextCol < 0){
        nextCol = 0;
    }
    else if(nextCol >= maxCol){
        nextCol = maxCol-1;
    }
    char nextPos = map[nextRow][nextCol];
    if(nextPos == TILE_PILLAR || nextPos == TILE_MONSTER || (nextCol == player.col && nextRow == player.row)){
        return STATUS_STAY;
    }
    if(nextPos == TILE_EXIT){
        if(player.treasure == 0){
            return STATUS_STAY;
        }
        map[player.row][player.col] = TILE_OPEN;
        player.col = nextCol;
        player.row = nextRow;
        map[nextRow][nextCol] = TILE_PLAYER;
        return STATUS_ESCAPE;
    }
    map[player.row][player.col] = TILE_OPEN;
    player.col = nextCol;
    player.row = nextRow;
    map[nextRow][nextCol] = TILE_PLAYER;
    if(nextPos == TILE_TREASURE){
        player.treasure++;
        return STATUS_TREASURE;
    }
    if(nextPos == TILE_AMULET){
        return STATUS_AMULET;
    }
    if(nextPos == TILE_DOOR){
        return STATUS_LEAVE;
    }
    return STATUS_MOVE;
}

/**
 * TODO: Student implement this function
 * Update monster locations:
 * We check up, down, left, right from the current player position.
 * If we see an obstacle, there is no line of sight in that direction, and the monster does not move.
 * If we see a monster before an obstacle, the monster moves one tile toward the player.
 * We should update the map as the monster moves.
 * At the end, we check if a monster has moved onto the player's tile.
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @param   player      Player object by reference for current location.
 * @return  Boolean value indicating player status: true if monster reaches the player, false if not.
 * @update map contents
 */
bool doMonsterAttack(char** map, int maxRow, int maxCol, const Player& player) {
    for(int r = player.row+1; r < maxRow; r++){
        if(map[r][player.col] == TILE_MONSTER){
            map[r][player.col] = TILE_OPEN;
            map[r-1][player.col] = TILE_MONSTER;
        }
        if(map[r][player.col] == TILE_PILLAR){
            break;
        }
    }
    for(int r = player.row-1; r >= 0; r--){
        if(map[r][player.col] == TILE_MONSTER){
            map[r][player.col] = TILE_OPEN;
            map[r+1][player.col] = TILE_MONSTER;
        }
        if(map[r][player.col] == TILE_PILLAR){
            break;
        }
    }
    for(int c = player.col+1; c < maxCol; c++){
        if(map[player.row][c] == TILE_MONSTER){
            map[player.row][c] = TILE_OPEN;
            map[player.row][c-1] = TILE_MONSTER;
        }
        if(map[player.row][c] == TILE_PILLAR){
            break;
        }
    }
    for(int c = player.col-1; c >= 0; c--){
        if(map[player.row][c] == TILE_MONSTER){
            map[player.row][c] = TILE_OPEN;
            map[player.row][c+1] = TILE_MONSTER;
        }
        if(map[player.row][c] == TILE_PILLAR){
            break;
        }
    }
    if(map[player.row][player.col] == TILE_MONSTER){
        return true;
    }
    return false;
}
