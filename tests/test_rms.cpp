#include "../include/rms_engine.h"
#include <cassert>

int main() {
    RiskState state;
    RMSEngine rms(state);

    Order valid{1, "AAPL", 100, 100.0};
    assert(rms.validateOrder(valid) == true);

    Order large{2, "AAPL", 10000, 100.0};
    assert(rms.validateOrder(large) == false);

    return 0;
}
