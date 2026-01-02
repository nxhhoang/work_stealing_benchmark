#ifndef HALF_STEALING_THREAD_H
#define HALF_STEALING_THREAD_H

#include "HalfDeque.h"
#include "Tasks.h"
#include "SimpleTDBarrier.h"
#include <thread>
#include <random>
#include <atomic>

class HalfStealingThread {
private:
    HalfDeque<Tasks*>** queues;   
    int myId;
    int numThreads;
    SimpleTDBarrier &tdBarrier;

public:
    std::atomic<long> totalStealAttempts{0};
    std::atomic<long> totalStealSuccesses{0};
    std::atomic<long> totalTasksStolen{0};

    HalfStealingThread(HalfDeque<Tasks*>** queues, int id, int numThreads, SimpleTDBarrier &tdBarriers)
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

                if (numThreads > 1) {
                    int victim = rand() % numThreads;
                    if (victim == myId) continue;

                    if (!queues[victim]->isEmpty()) {
                        tdBarrier.setActive(true);
                        totalStealAttempts++;

                        int stolenCount = queues[victim]->stealFromVictim(queues[myId]);

                        if (stolenCount > 0) {
                            task = queues[myId]->popBottom();
                            totalStealSuccesses++;
                            totalTasksStolen += stolenCount;
                        } 
                        
                        if (task == nullptr) {
                            tdBarrier.setActive(false);
                        }
                    }
                }

                if (tdBarrier.isTerminated()) {
                    return;
                }
            }
        }
    }
};

#endif // HALF_STEALING_THREAD_H