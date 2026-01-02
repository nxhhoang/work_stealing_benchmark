#ifndef CIRCULAR_ARRAY_H
#define CIRCULAR_ARRAY_H
#include "Tasks.h"

class CircularArray {
private:
    int logCapacity;
    Tasks** tasks;

public:
    CircularArray(int logCapacity) {
        this->logCapacity = logCapacity;
        tasks = new Tasks*[1 << logCapacity];
    }

    int capacity() {
        return 1 << logCapacity;
    }

    Tasks* get(int i) {
        return tasks[i % capacity()];
    }

    void put (int i, Tasks* task) {
        tasks[i % capacity()] = task;
    }

    CircularArray* resize(int bottom, int top) {
        CircularArray* newTasks = new CircularArray(logCapacity + 1);
        for (int i = top; i < bottom; i++) {
            newTasks->put(i, get(i));
        }
        return newTasks;
    }

    ~CircularArray() {
        if (tasks) {
            delete tasks;
        }
    }
};  

#endif // CIRCULAR_ARRAY_H