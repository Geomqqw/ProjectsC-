#include "parser.h"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

void ParseCoinInfo(const std::string& rawJson, CoinData& coin) {
    if (rawJson.empty()) return;
    try {
        json j = json::parse(rawJson);

        coin.name = j.value("name", coin.name); // value() с дефолтом — не кинет исключение, если поля нет

        if (j.contains("description") && j["description"].contains("en")) {
            std::string desc = j["description"]["en"].get<std::string>();
            if (desc.size() > 300) desc = desc.substr(0, 300) + "..."; // описание у CoinGecko длинное
            coin.description = desc;
        }

        if (j.contains("market_data")) {
            auto& md = j["market_data"];
            coin.price = md["current_price"]["usd"].get<double>();
            coin.change24h = md.value("price_change_percentage_24h", 0.0);
        }
    } catch (const json::exception&) {
        coin.description = "Failed to parse coin info";
    }
}

void ParseMarketChart(const std::string& rawJson, CoinData& coin) {
    if (rawJson.empty()) return;
    try {
        json j = json::parse(rawJson);
        coin.chartX.clear();
        coin.chartY.clear();

        // формат ответа: "prices": [[timestamp_ms, price], [timestamp_ms, price], ...]
        for (auto& point : j["prices"]) {
            double timestampMs = point[0].get<double>();
            double price = point[1].get<double>();
            coin.chartX.push_back(timestampMs / 1000.0); // ImPlot ждёт секунды для оси времени
            coin.chartY.push_back(price);
        }
        coin.loaded = true;
    } catch (const json::exception&) {
        coin.loaded = false;
    }
}
