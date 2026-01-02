#ifndef UNBOUNDED_DEQUE_H
#define UNBOUNDED_DEQUE_H
#include "DEQue.h"
#include "CircularArray.h"

class UnBoundedDeque : public DEQue {
private:    
    const int LOG_CAPACITY = 4;
    volatile CircularArray* tasks;
    volatile int bottom;
    std::atomic<int> top;

public:
    UnBoundedDeque(int logCapacity) {
        tasks = new CircularArray(logCapacity);
        top.store(0);
        bottom = 0;
    }

    bool isEmpty() {
        int localTop = top.load();
        int localBottom = bottom;
        return (localBottom <= localTop);
    }

    void pushBottom(Tasks* task) {
        int oldBottom = bottom;
        int oldTop = top.load();

        // CircularArray* currentTasks = _cast<CircularArray*>(tasks); // Problem
        CircularArray* currentTasks = const_cast<CircularArray*>(tasks);
        int size = oldBottom - oldTop;
        if (size >= currentTasks->capacity() - 1) {
            currentTasks = currentTasks->resize(oldBottom, oldTop);
            tasks = currentTasks;
        }
        currentTasks->put(oldBottom, task);
        bottom = oldBottom + 1;
    }

    Tasks* popTop();
    Tasks* popBottom();
};

#endif // UNBOUNDED_DEQUE_H