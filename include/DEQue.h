#ifndef DEQUE_H
#define DEQUE_H
#include "Tasks.h"

class DEQue {
public:
    virtual void pushBottom(Tasks* task) = 0;
    virtual Tasks* popBottom() = 0;
    virtual Tasks* popTop() = 0;
    virtual bool isEmpty() = 0;
    virtual ~DEQue() = default;
};


#endif // DEQUE_H