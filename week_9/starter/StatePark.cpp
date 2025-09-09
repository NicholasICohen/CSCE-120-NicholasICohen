# include "Passport.h"

using std::string, std::vector;

// TODO: implement constructor using member initializer list

string StatePark::getParkName() {
	return parkName;
}

double StatePark::getEntranceFee() {
	return entranceFee;
}

double StatePark::getTrailMiles() {
	return trailMiles;
}

void StatePark::addCamper(Passport* camper) {
	//INFO(camper)
	camperLog.push_back(camper);
}

double StatePark::getRevenue() {
	double revenue;
	for(Passport* camper : camperLog){
		if(camper->checkJuniorPassport()){
			revenue += entranceFee/2;
			continue;
		}
		revenue += entranceFee;
	}
	return revenue;
}

void StatePark::getInfo(){
	std::cout << parkName << " " << trailMiles << " " << entranceFee << std::endl;
}
