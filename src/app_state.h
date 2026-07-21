#pragma once
#include <string>
#include <vector>
#include <mutex>


struct CoinData {

	std::string id;
	std::string description;
	std::string name;
	double price = 0.0;
	double change24h = 0.0;

	std::vector<double> chartX;
	std::vector<double> chartY;
	bool loaded = false;

};

struct AppState {


	std::mutex mutex;
	CoinData btc;
	CoinData eth;


};




