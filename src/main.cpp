#include <iostream>
#include <thread>
#include <queue>
#include <condition_variable>

#include "../include/order.h"
#include "../include/risk_state.h"
#include "../include/rms_engine.h"

std::queue<Order> orderQueue;
std::mutex queueMutex;
std::condition_variable cv;

void producer() {
    for (int i = 1; i <= 20; i++) {
        Order o{i, "AAPL", 50 + i * 10, 150.0};

        {
            std::lock_guard<std::mutex> lock(queueMutex);
            orderQueue.push(o);
        }
        cv.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void consumer(RMSEngine& rms) {
    while (true) {
        std::unique_lock<std::mutex> lock(queueMutex);
        cv.wait(lock, [] { return !orderQueue.empty(); });

        Order o = orderQueue.front();
        orderQueue.pop();
        lock.unlock();

        rms.processOrder(o);
    }
}

int main() {
    RiskState state;
    RMSEngine rms(state);

    std::thread t1(producer);
    std::thread t2(consumer, std::ref(rms));

    t1.join();
    t2.join();

    return 0;
}
