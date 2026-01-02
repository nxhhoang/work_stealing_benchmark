#ifndef WORK_SHARING_THREAD_H
#define WORK_SHARING_THREAD_H

#include "Tasks.h"
#include <mutex>
#include "SimpleTDBarrier.h"
#include <queue>
#include <random>
#include <algorithm>
#include <atomic>

using namespace std;

class WorkSharingThread {
private:
    queue<Tasks*>* queues;
    int myId;
    int numThreads;
    const int THRESHOLD = 5;
    mutex* mutexes;
    SimpleTDBarrier &tdBarriers;

public:
    atomic<long> totalStealAttempts{0};   
    atomic<long> totalStealSuccesses{0};  
    atomic<long> totalTasksStolen{0};     

    WorkSharingThread(queue<Tasks*>* queues, int id, int numThreads, mutex* mutexes, SimpleTDBarrier &tdBarriers)
        : queues(queues), myId(id), numThreads(numThreads), mutexes(mutexes), tdBarriers(tdBarriers) {}

    void run() {
        tdBarriers.setActive(true); 
        bool amIActive = true;

        while(true) {
            Tasks* task = nullptr;
            {
                std::lock_guard<std::mutex> lock(mutexes[myId]);
                if (queues[myId].size()) {
                    if (!amIActive) {
                        tdBarriers.setActive(true);
                        amIActive = true;
                    }

                    task = queues[myId].front();
                    queues[myId].pop();
                }
            }

            if (task) task->compute();

            int size = queues[myId].size();
            bool shouldBalance = false;

            if (size == 0) {
                if (amIActive) {
                    tdBarriers.setActive(false);
                    amIActive = false;
                }
                shouldBalance = true; 
            } else {
                mt19937 rng(random_device{}());
                uniform_int_distribution<int> probDist(0, size);
                if (probDist(rng) == size) {
                    shouldBalance = true;
                }
            }

            if (shouldBalance) {
                mt19937 rng(random_device{}());
                uniform_int_distribution<int> victimDist(0, numThreads - 1);
                int victim = victimDist(rng);

                if (victim != myId) {
                    totalStealAttempts++;
                    int minId = min(myId, victim);
                    int maxId = max(myId, victim);

                    scoped_lock lock(mutexes[minId], mutexes[maxId]);
                    
                    int moved = balance(queues[myId], queues[victim]);
                    
                    if (moved > 0) {
                        totalStealSuccesses++;
                        totalTasksStolen += moved;
                    }
                }
            }

            if (queues[myId].empty()) {
                if (!amIActive && tdBarriers.isTerminated()) {
                    return;
                }
                std::this_thread::yield(); 
            }
        }
    }

    int balance(queue<Tasks*>& q0, queue<Tasks*>& q1) {
        queue<Tasks*>& qMin = (q0.size() < q1.size()) ? q0 : q1;
        queue<Tasks*>& qMax = (q0.size() < q1.size()) ? q1 : q0;

        int diff = qMax.size() - qMin.size();
        int movedCount = 0;

        if (diff > THRESHOLD) {
            while (qMax.size() > qMin.size()) {
                Tasks* t = qMax.front();
                qMax.pop();
                if (t == nullptr) break;
                qMin.push(t);
                movedCount++;
            }
        }
        return movedCount;
    }
};

#endif
