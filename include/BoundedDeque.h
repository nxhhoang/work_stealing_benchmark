#ifndef BOUNDED_DEQUE_H
#define BOUNDED_DEQUE_H
#include "DEQue.h"

class BoundedDeque : public DEQue {
private:
    Tasks** tasks;
    volatile int bottom;
    AtomicStampedRef* top; 
    int capacity;

public:    
    BoundedDeque(int capacity) : capacity(capacity) {
        tasks = new Tasks*[capacity];
        top = new AtomicStampedRef(0, 0);
        bottom = 0;
    }

    void pushBottom(Tasks* task) {
        if (bottom - top->getReference() >= capacity) return;
        tasks[bottom] = task;
        bottom++;
    }

    bool isEmpty() {
        return !(top->getReference() < bottom);
    }

    Tasks* popBottom();
    Tasks* popTop();
};
#endif // BOUNDED_DEQUE_H