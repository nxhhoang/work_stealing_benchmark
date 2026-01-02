#ifndef HALF_DEQUE_H
#define HALF_DEQUE_H

#include "Tasks.h"
#include <atomic>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstring>

const int DEQ_SIZE = 1024 * 512; 

struct alignas(16) StealRange {
    int top;
    int last;
    uint64_t tag; 

    bool operator==(const StealRange& other) const {
        return top == other.top && last == other.last && tag == other.tag;
    }
    bool operator!=(const StealRange& other) const {
        return !(*this == other);
    }
};

template<typename V>
class HalfDeque {
private:
    std::vector<V> deq;
    std::atomic<int> bottom;
    std::atomic<StealRange> stealRange;
    
    StealRange prevStealRange; 

    int floor_pow2(int n) {
        if (n <= 0) return 1;
        return 1 << (31 - __builtin_clz(n));
    }

    int ceil_pow2(int n) {
        if (n <= 1) return 1;
        return 1 << (32 - __builtin_clz(n - 1));
    }

    bool is_pow2(int n) {
        return (n > 0) && ((n & (n - 1)) == 0);
    }

public:
    HalfDeque() {
        deq.resize(DEQ_SIZE, nullptr);
        bottom.store(0);
        StealRange initSR = {0, -1, 0};
        stealRange.store(initSR);
        prevStealRange = initSR;
    }

    int getLen() const {
        int b = bottom.load(std::memory_order_relaxed);
        int t = stealRange.load(std::memory_order_relaxed).top;
        return std::max(0, b - t);
    }

    bool isEmpty() const {
        return getLen() == 0;
    }

    bool pushBottom(V task) {
        int len = getLen();
        if (len >= DEQ_SIZE) return false;
        
        int b = bottom.load(std::memory_order_relaxed);
        deq[b] = task;
        bottom.store(b + 1, std::memory_order_release); 

        len = (b + 1) - stealRange.load(std::memory_order_relaxed).top;
        StealRange oldSR = stealRange.load(std::memory_order_acquire);

        if (is_pow2(len)) {
            int max_val = std::max(1, len / 2); 

            StealRange newSR = oldSR;
            newSR.last = newSR.top + max_val - 1;
            newSR.tag = oldSR.tag + 1;
            
            if (stealRange.compare_exchange_strong(oldSR, newSR)) {
                prevStealRange = newSR;
            }
        } 
        else if (oldSR != prevStealRange) {
            StealRange newSR = oldSR;
            int target = floor_pow2(len) / 2; 
            newSR.last = newSR.top + std::max(1, target) - 1;
            newSR.tag = oldSR.tag + 1;

            if (stealRange.compare_exchange_strong(oldSR, newSR)) {
                prevStealRange = newSR;
            }
        }

        return true;
    }

    V popBottom() {
        while (true) {
            int len = getLen();
            if (len == 0) return nullptr;

            StealRange oldSR = stealRange.load(std::memory_order_acquire);

            if (is_pow2(len)) {
                StealRange newSR = oldSR;
                int max_val = std::max(1, len / 4); 
                newSR.last = newSR.top + max_val - 1;
                newSR.tag = oldSR.tag + 1;
                
                if (stealRange.compare_exchange_strong(oldSR, newSR)) {
                    prevStealRange = newSR;
                    break; 
                }
            } else if (oldSR != prevStealRange) {
                StealRange newSR = oldSR;
                int target = floor_pow2(len) / 2;
                newSR.last = newSR.top + std::max(1, target) - 1;
                newSR.tag = oldSR.tag + 1;

                if (stealRange.compare_exchange_strong(oldSR, newSR)) {
                    prevStealRange = newSR;
                    break;
                }
            } else break; 
        }

        int b = bottom.load(std::memory_order_relaxed) - 1;
        bottom.store(b, std::memory_order_relaxed); 

        V e = deq[b];
        StealRange oldSR = stealRange.load(std::memory_order_acquire);

        if (b > oldSR.last) return e;

        if (oldSR.top > oldSR.last) {
            bottom.store(0, std::memory_order_relaxed);
            return nullptr;
        }

        StealRange emptySR = oldSR;
        emptySR.top = oldSR.last + 1; 
        emptySR.tag = oldSR.tag + 1;

        if (stealRange.compare_exchange_strong(oldSR, emptySR)) {
            prevStealRange = emptySR; 
            return e;
        } else {
            return nullptr;
        }
    }

    int stealFromVictim(HalfDeque<V>* thiefDeque) {
        StealRange oldSR = stealRange.load(std::memory_order_acquire);
        int oldLen = getLen(); 
        int rangeLen = oldSR.last - oldSR.top + 1;
        int pLen = thiefDeque->getLen();

        if (pLen > 2 * rangeLen - 2) return 0;

        int numToSteal = rangeLen - pLen / 2;
        if (numToSteal <= 0) return 0;

        std::vector<V> stolenBuffer;
        stolenBuffer.reserve(numToSteal);
        for (int i = 0; i < numToSteal; ++i) {
            stolenBuffer.push_back(deq[oldSR.top + i]);
        }

        int nextPow2 = floor_pow2(oldLen);
        int newSRLen = std::max(1, nextPow2 / 4);

        StealRange newVictimSR;
        newVictimSR.top = oldSR.top + numToSteal; 
        newVictimSR.last = newVictimSR.top + newSRLen - 1; 
        newVictimSR.tag = oldSR.tag + 1;
        
        if (stealRange.compare_exchange_strong(oldSR, newVictimSR)) {
            for (auto item : stolenBuffer) {
                thiefDeque->pushBottom(item); 
            }
            return numToSteal;
        } else {
            return 0; 
        }
    }
};

#endif // HALF_DEQUE_H