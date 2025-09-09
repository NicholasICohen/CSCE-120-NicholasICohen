#include<iostream>
#include<string>
#include<sstream>
#include<fstream>
#include "Game.h"
using std::string, std::vector;

Game::Game(): players({}), suits({}), ranks({}), 
    deck({}), drawPile({}), discardPile({}) {}

void Game::loadDeckFromFile(string filename){
    std::ifstream loadFile(filename);
    if(!loadFile.is_open()){
        throw std::runtime_error("error opening file");
    }
    string cardLine, cRank, cSuit;
    getline(loadFile,cardLine);
    unsigned int i, j = 0;
    for(i = 0; i < cardLine.size(); i++){
        if(cardLine.at(i) == ' '){
            suits.push_back(cardLine.substr(j,i-j));
            //std::cout << suits.back() << "." <<  std::endl;
            j = i+1;
        }
    }
    if(i != j) suits.push_back(cardLine.substr(j,i-j));
    //std::cout << suits.back() << "." << std::endl;
    cardLine.clear();
    getline(loadFile,cardLine);
    j = 0;
    for(i = 0; i < cardLine.size(); i++){
        if(cardLine.at(i) == ' '){
            ranks.push_back(cardLine.substr(j,i-j));
            //std::cout << ranks.back() << "." <<  std::endl;
            j = i+1;
        }
    }
    if(i != j) ranks.push_back(cardLine.substr(j,i-j));
    //std::cout << ranks.back() << "." <<  std::endl;
    bool cont = true;
    while(loadFile >> cRank){
        if(!(loadFile >> cSuit)){
            throw std::runtime_error("error reading file card missing data");
        }
        cont = false;
        for(string& s : suits){
            if(s == cSuit){
                cont = true;
                break;
            }
        }
        if(!cont){
            throw std::runtime_error("error reading file, nonexistant suit");
        }
        cont = false;
        for(string& r : ranks){
            if(r == cRank){
                cont = true;
                break;
            }
        }
        if(!cont){
            throw std::runtime_error("error reading file, nonexistent rank");
        }
        try{
            deck.push_back(new Card(cRank,cSuit));
            //std::cout << deck.back()->getRank() << " " << deck.back()->getSuit() << std::endl; 
        }
        catch(...){
            throw std::runtime_error("error creating card");
        }
    }
    loadFile.close();
    for(unsigned int i = deck.size(); i > 0; i--){
        drawPile.push_back(deck.at(i-1));
    }
}

void Game::addPlayer(bool isAI){
    players.push_back(new Player(isAI));
}

void Game::drawCard(Player* p){
    if(drawPile.size() > 0){
        p->addToHand(drawPile.back());
        drawPile.pop_back();
        return;
    }
    if(discardPile.size()<2){
        throw std::runtime_error("error not enough cards in discard and draw piles");
    }
    std::cout << "Draw pile, empty, flipping the discard pile." << std::endl;
    drawPile.clear();
    for(int i = discardPile.size() - 2; i >= 0; i--){
        drawPile.push_back(discardPile.at(i));
    }
    Card* card = discardPile.back();
    discardPile.clear();
    discardPile.push_back(card);
    p->addToHand(drawPile.back());
    drawPile.pop_back();
}

//deals numCards cards to each player
Card* Game::deal(int numCards){
    //std::cout << "start deal" << std::endl;
    discardPile.push_back(drawPile.back());
    drawPile.pop_back();
    if(numCards*players.size() > drawPile.size()){
        throw std::runtime_error("not enough cards");
    }
    unsigned int i;
    for(i = 0; i < numCards*players.size(); i++){
        //std::cout << "currently dealing to player " << i%players.size() << std::endl;
        players.at(i%players.size())->addToHand(drawPile.back());
        //std::cout << "dealt card " << drawPile.back()->getRank() << " " << drawPile.back()->getSuit() << std::endl;
        drawPile.pop_back();
        //std::cout << "." << std::endl;
    }
    //std::cout << "finish deal" << std::endl;
    return discardPile.back();
}

string Game::mostPlayedSuit(){
    // TODO: Return the suit which has been played the most times
    // if there is a tie, choose any of the tied suits
    int* counterArr = new int[suits.size()]{0};
    for(unsigned int i = 0; i < suits.size(); i++){
        for(Card* card : deck){
            if(card->getSuit() == suits.at(i)){
                counterArr[i] += card->getTimesPlayed();
            }
        }
    }
    /*
    for(Card* card : deck){
        for(unsigned int i = 0; i < deck.size(); i ++){
            if(suits.at(i) == card->getSuit()){
                counterArr[i] += card->getTimesPlayed();
            }
        }
    }*/
    int mostPlayed = 0, timesPlayed = counterArr[0];
    for(unsigned int i = 1; i < suits.size(); i++){
        if(counterArr[i] > timesPlayed){
            mostPlayed = i;
            timesPlayed = counterArr[i];
        }
    }
    delete[] counterArr;
    return suits.at(mostPlayed);
}

int Game::runGame(){
    int p;
    Card* pCard;
    std::string cRank, cSuit;
    cSuit = discardPile.back()->getSuit();
    cRank = discardPile.back()->getRank();
    bool play = true;
    try{
        while(play){
            p = 0;
            for(Player* player : players){
                std::cout << "Player " << p << "'s turn!" << std::endl;
                pCard = player->playCard(this->suits,cRank,cSuit);
                if(pCard == nullptr){
                    drawCard(player);
                    std::cout << "Player " << p << " draws a card." << std::endl;
                    p++;
                    continue;
                }
                discardPile.push_back(pCard);
                if(cRank == "8"){
                    std::cout << "Player " << p << " plays " << pCard->getRank() << " " << pCard->getSuit() << " and changes the suit to " << cSuit << "." << std::endl;
                }
                else{
                    std::cout << "Player " << p << " plays " << pCard->getRank() << " " << pCard->getSuit() << "." << std::endl;
                }
                if(player->getHandSize() == 0){
                    play = false;
                    return p;
                }
                if(discardPile.size() < 2 && drawPile.size() == 0){
                    std::cout << "Player " << p << " cannot draw a card." << std::endl;
                    return -1;
                }
                p++;
            }
        }
    }
    catch(std::exception &e){
        //std::cout << e.what() << std::endl;
        std::cout << "Player " << p << " cannot draw a card." << std::endl;
        return -1;
    }
    return -1;
}

//Destructor--Deallocates all the dynamic memory we allocated
Game::~Game(){
    for (unsigned int i = 0; i < deck.size(); i++){
        delete deck.at(i);
    }
    for (unsigned int i = 0; i < players.size(); i++) {
        delete players.at(i);
    }
}