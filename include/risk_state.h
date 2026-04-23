#pragma once
#include <unordered_map>
#include <mutex>
#include <string>

class RiskState {
private:
    std::unordered_map<std::string, int> positions;
    std::mutex mtx;

public:
    void updatePosition(const std::string& symbol, int qty) {
        std::lock_guard<std::mutex> lock(mtx);
        positions[symbol] += qty;
    }

    int getPosition(const std::string& symbol) {
        std::lock_guard<std::mutex> lock(mtx);
        return positions[symbol];
    }
};
