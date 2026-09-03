#include "BoundedDeque.h"

Tasks* BoundedDeque::popBottom() {
    if (bottom == 0) return nullptr;

    int newBottom = --bottom;
    Tasks* r = tasks[newBottom];

    int stamp;
    int oldTop = top->get(&stamp);
    int newTop = 0;
    int oldStamp = stamp;
    int newStamp = oldStamp + 1;

    if (newBottom > oldTop)
        return r;

    if (newBottom == oldTop) {
        bottom = 0;
        if (top->compareAndSet(oldTop, newTop, oldStamp, newStamp)) 
            return r;
    }
    bottom = 0;
    top->set(newTop, newStamp);
    return nullptr;
}

Tasks* BoundedDeque::popTop() {
    int stamp;
    int oldTop = top->get(&stamp);
    int newTop = oldTop + 1;
    int oldStamp = stamp;

    if (bottom <= oldTop) 
        return nullptr;
    Tasks* r = tasks[oldTop];

    if (top->compareAndSet(oldTop, newTop, oldStamp, oldStamp)) 
        return r;

    return nullptr;
}
