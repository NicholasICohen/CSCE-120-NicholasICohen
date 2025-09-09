# include "Passport.h"

using std::string, std::vector;

// TODO: implement constructor using member initializer list

string Passport::getCamperName() {
	return camperName;
}

bool Passport::checkJuniorPassport() {
	return isJuniorPassport;
}

void Passport::addParkVisited(StatePark* park) {
	//INFO(park)
	parksVisited.push_back(park);
	park->addCamper(this);
}

double Passport::getMilesHiked() {
	double milesHiked = 0;
	for(StatePark* park : parksVisited){
		milesHiked+=park->getTrailMiles();
	}
	return milesHiked;
}

int Passport::getHikerLevel() {
	if(isJuniorPassport){
		return static_cast<int>(getMilesHiked())/50;
	}
	return static_cast<int>(getMilesHiked())/100;
}
