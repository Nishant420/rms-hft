#pragma once

struct RiskLimits {
    int max_position = 1000;
    int max_order_size = 500;
    double max_notional = 1e6;
};
