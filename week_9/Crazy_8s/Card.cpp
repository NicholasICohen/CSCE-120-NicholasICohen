#include<cctype>
#include<stdexcept>
#include "Card.h"
using std::string;

Card::Card(string rank, string suit) : rank(rank), suit(suit), timesPlayed(0) {
    if(rank.size() == 0 || suit.size() == 0){
        throw std::invalid_argument("error empty input");
    }
    char c;
    for(unsigned int i = 0; i < rank.size(); i++){
        c = rank.at(i);
        if(!((c > 47 && c < 58) || (c > 64 && c < 91) || (c > 96 && c < 123))){
            throw std::invalid_argument("error non alphanumeric character not allowed");
        }
    }
    for(unsigned int i = 0; i < suit.size(); i++){
        c = suit.at(i);
        if(!((c > 47 && c < 58) || (c > 64 && c < 91) || (c > 96 && c < 123))){
            throw std::invalid_argument("error non alphanumeric character not allowed");
        }
    }
}

string Card::getRank(){
    return rank;
}

string Card::getSuit(){     
    return suit;
}

int Card::getTimesPlayed(){
    return timesPlayed;
}

bool Card::canBePlayed(string currentRank, string currentSuit){
    if(rank == "8" || currentRank == rank || currentSuit == suit){
        return true;
    }
    return false;
}

void Card::play(){
    timesPlayed++;
}