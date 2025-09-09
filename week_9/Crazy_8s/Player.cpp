#include<iostream>
#include<sstream>
#include "Player.h"
using std::vector, std::string, std::size_t;

Player::Player(bool isAI) :isAI(isAI), hand({}) {}

void Player::addToHand(Card* c){
    hand.push_back(c);
}

size_t Player::getHandSize(){
    return hand.size();
}

std::string Player::getHandString(){
    std::stringstream handString;
    for(unsigned int i = 0; i < hand.size(); i++){
        handString << hand.at(i)->getRank() << " " << hand.at(i)->getSuit();
        if(i != hand.size()-1){
            handString << ", ";
        }
    }
    return handString.str();
}

Card* Player::playCard(vector<string> const& suits, string& currentRank, string& currentSuit){
    if(isAI){
        Card* pCard;
        //for(unsigned int i = hand.size(); i > 0; i--){
        for(unsigned int i = 0; i < hand.size();i++){
            pCard = hand.at(i);
            if(pCard->canBePlayed(currentRank,currentSuit)) {
                pCard->play();
                hand.erase(hand.begin() + i);
                currentRank = pCard->getRank();
                currentSuit = pCard->getSuit();
                return pCard;
            }
        }
        return nullptr;
    }
    std::cout << "Your hand contains: " << this->getHandString() << std::endl;
    std::cout << "The next card played must be a " << currentRank << " or " << currentSuit << std::endl;
    std::cout << "What would you like to play? (enter \"draw card\" to draw a card)" << std::endl;
    string inputSuit, inputRank;
    Card* curCard;
    unsigned int i;
    std::cin >> inputRank >> inputSuit;
    while(inputRank != "draw" || inputSuit != "card"){
        if(inputRank == "draw" || inputSuit == "card"){
            return nullptr;
        }
        //std::cout << "start of iteration" << std::endl;
        for(i = 0; i < hand.size();i++){
            curCard = hand.at(i);
            if(inputSuit == curCard->getSuit() && inputRank == curCard->getRank()){
                break;
            }
        }
        //Sstd::cout << i << std::endl;
        if(i >= hand.size()){
            std::cout << "That's not a card you have. Try again." << std::endl;
            std::cin >> inputRank >> inputSuit;
            continue;
        }
        if(!curCard->canBePlayed(currentRank,currentSuit)){
            std::cout << "You can't play that card. Try again." << std::endl;
            std::cin >> inputRank >> inputSuit;
            continue;
        }
        if(curCard->getRank() == "8"){
            unsigned int pos = i;
            currentRank = "8";
            std::cout << "What suit would you like to declare?" << std::endl;
            while(true){
                std::cin >> inputSuit;
                for(i = 0; i < suits.size();i++){
                    if(suits.at(i)==inputSuit){
                        currentSuit = inputSuit;
                        curCard->play();
                        hand.erase(hand.begin() + pos);
                        return curCard;
                    }
                }
                std::cout << "That's not a suit in this deck. Try again." << std::endl;
            }
        }
        else{
            curCard->play();
            currentRank = curCard->getRank();
            currentSuit = curCard->getSuit();
            hand.erase(hand.begin() + i);
            return curCard;
        }
        std::cin >> inputRank >> inputSuit;
    }
    return nullptr;
}