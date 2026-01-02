#ifndef SIMPLE_TD_BARRIER_H
#define SIMPLE_TD_BARRIER_H
#include<iostream>
#include<atomic>

class SimpleTDBarrier {
private:
    std::atomic<int> count;
public:
    SimpleTDBarrier(int n) {
        count.store(n);
    }

    void setActive(bool active) {
        if (active) count++;
        else count--;
    }

    bool isTerminated() {
        // cout << "isTermi " << count.load() << endl;
        return count.load() == 0;
    }
};

#endif // SIMPLE_TD_BARRIER_H