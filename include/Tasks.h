#ifndef TASKS_H
#define TASKS_H

#include "AtomicStampReference.h"
#include <thread>
#include <chrono>
#include <random>

using namespace std;

class Tasks {
private:
    int time;

public:
    Tasks();  
    void compute();
    int getTime();
};

#endif // TASKS_H
