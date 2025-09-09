# include "Database.h"

using std::string, std::vector;

// TODO: implement constructor using member initializer list

Database::~Database() {
	for (unsigned int i = 0; i < stateParkList.size(); ++i) {
		delete stateParkList.at(i);
	}
	
	for (unsigned int i = 0; i < camperList.size(); ++i) {
		delete camperList.at(i);
	}
}

void Database::addStatePark(string parkName, double entranceFee, double trailMiles) {
	//INFO(parkName)
	//INFO(entranceFee)
	//INFO(trailMiles)
	StatePark* newPark = new StatePark(parkName,entranceFee,trailMiles);
	stateParkList.push_back(newPark);
}

void Database::addPassport(string camperName, bool isJuniorPassport) {
	//INFO(camperName)
	//INFO(isJuniorPassport)
	Passport* newPass = new Passport(camperName,isJuniorPassport);
	camperList.push_back(newPass);
}

void Database::addParkToPassport(string camperName, string parkName) {
	//INFO(camperName)
	//INFO(parkName)
	for(Passport* pass : camperList){
		if(pass->getCamperName() == camperName){
			for(StatePark* park : stateParkList){
				if(park->getParkName() == parkName){
					pass->addParkVisited(park);
					break;
				}
			}
			break;
		}
	}
}

vector<string> Database::getParksInRevenueRange(double lowerBound, double upperBound) {
	//INFO(lowerBound)
	//INFO(upperBound)
	//std::cout << "hey!! : " << lowerBound << " " << upperBound << std::endl;
	vector<std::string> parksInBound;
	double revenue;
	for(StatePark* park : stateParkList){
		//park->getInfo();
		revenue = park->getRevenue();
		if(revenue >= lowerBound && revenue <= upperBound) parksInBound.push_back(park->getParkName());
		//std::cout << parksInBound.size() << std::endl;
	}
	return parksInBound;
}

vector<string> Database::getHikersAtLeastLevel(int level) {
	//INFO(level)
	vector<std::string> hikersAtLevel;
	for(Passport* camper : camperList){
		if(camper->getHikerLevel() >= level) hikersAtLevel.push_back(camper->getCamperName());
	}
	return hikersAtLevel;
}
