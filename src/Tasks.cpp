#include "Tasks.h"

Tasks::Tasks() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 60); 
    time = dist(gen);
}

void Tasks::compute() {
    auto start = std::chrono::high_resolution_clock::now();
    while (std::chrono::high_resolution_clock::now() - start < std::chrono::microseconds(time * 10)) { 
    }
    cnt.fetch_add(1, std::memory_order_relaxed);
}

int Tasks::getTime() {
    return time;
}