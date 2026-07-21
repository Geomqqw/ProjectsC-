#pragma once
#include "app_state.h"



void ParseCoinInfo(const std::string& rawJson, CoinData& coin);
void ParseMarketChart(const std::string& rawJson, CoinData& coin);


