#pragma once
#include "order.h"
#include "risk_limits.h"
#include "risk_state.h"
#include <iostream>

class RMSEngine {
private:
    RiskLimits limits;
    RiskState& state;

public:
    RMSEngine(RiskState& rs) : state(rs) {}

    bool validateOrder(const Order& order) {
        if (order.quantity > limits.max_order_size)
            return false;

        int currentPos = state.getPosition(order.symbol);
        if (currentPos + order.quantity > limits.max_position)
            return false;

        double notional = order.quantity * order.price;
        if (notional > limits.max_notional)
            return false;

        return true;
    }

    void processOrder(const Order& order) {
        if (validateOrder(order)) {
            state.updatePosition(order.symbol, order.quantity);
            std::cout << "ACCEPTED: " << order.id << std::endl;
        } else {
            std::cout << "REJECTED: " << order.id << std::endl;
        }
    }
};
