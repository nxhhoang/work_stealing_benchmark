#ifndef WORK_STEALING_THREAD_H
#define WORK_STEALING_THREAD_H

#include "DEQue.h"
#include "Tasks.h"
#include "SimpleTDBarrier.h"
#include <thread>
#include <random>
#include <atomic>

class WorkStealingThread {
private:
    DEQue** queues;  
    int myId;
    int numThreads;
    SimpleTDBarrier &tdBarrier;

public:
    std::atomic<long> totalStealAttempts{0};
    std::atomic<long> totalStealSuccesses{0};
    std::atomic<long> totalTasksStolen{0};

    WorkStealingThread(DEQue** queues, int id, int numThreads, SimpleTDBarrier &tdBarriers)
        : queues(queues), myId(id), numThreads(numThreads), tdBarrier(tdBarriers) {}

    void run() {
        Tasks* task = queues[myId]->popBottom();
        tdBarrier.setActive(true);
        while (true) {
            while (task != nullptr) {
                task->compute();
                task = queues[myId]->popBottom();
            }
            tdBarrier.setActive(false);
            while (task == nullptr) {
                std::this_thread::yield();

                int victim = rand() % numThreads;

                if (queues[victim]->isEmpty() == 0) {
                    tdBarrier.setActive(true);
                    totalStealAttempts++;
                    task = queues[victim]->popTop();
                    if (task == nullptr) 
                        tdBarrier.setActive(false);
                    else {
                        totalStealSuccesses++;
                        totalTasksStolen++;
                    }
                }
                if (tdBarrier.isTerminated())
                    return;
            }
        }
    }
};

#endif // WORK_STEALING_THREAD_H
