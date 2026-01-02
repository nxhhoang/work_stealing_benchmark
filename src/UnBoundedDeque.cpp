#include "UnBoundedDeque.h"

Tasks* UnBoundedDeque::popTop() {
    int oldTop = top.load();
    int newTop = oldTop + 1;
    int oldBottom = bottom;
    CircularArray* currentTask = const_cast<CircularArray*>(tasks);
    int size = oldBottom - oldTop;
    if (size <= 0) return nullptr;
    Tasks* r = currentTask->get(oldTop);
    if (top.compare_exchange_strong(oldTop, newTop)) 
        return r;
    return nullptr;
}

Tasks* UnBoundedDeque::popBottom() {
    int newBottom = -- bottom;
    int oldTop = top.load();
    int newTop = oldTop + 1;
    int size = newBottom - oldTop;

    if (size < 0) {
        bottom = oldTop;
        return nullptr;
    }

    Tasks* r = const_cast<CircularArray*>(tasks)->get(newBottom);
    if (size > 0)
        return r;

    if (!top.compare_exchange_strong(oldTop, newTop)) 
        r = nullptr;

    bottom = newTop;
    return r;
}