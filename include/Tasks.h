#ifndef TASKS_H
#define TASKS_H

#include "AtomicStampReference.h"
#include <thread>
#include <chrono>
#include <random>
#include <atomic>

using namespace std;

class Tasks {
private:
    int time;
    std::atomic<int> cnt{0};

public:
    Tasks();  
    void compute();
    int getTime();
    int getCnt() const { return cnt.load(std::memory_order_relaxed); }
    void resetCnt() { cnt.store(0, std::memory_order_relaxed); }
};

#endif // TASKS_H
