#ifndef ATOMIC_STAMP_REFERENCE
#define ATOMIC_STAMP_REFERENCE
#include<iostream>
#include<atomic>

class AtomicStampedRef {
private:
    struct StampedRef {
        int ref;
        int stamp;

        bool operator==(const StampedRef& other) const {
            return ref == other.ref && stamp == other.stamp;
        }
    };

    std::atomic<StampedRef> stampRef;
public:

    AtomicStampedRef(int ref, int stamp) {
        stampRef.store({ref, stamp});
    }

    bool attemptStamp(int expectReference, int newStamp);
    bool compareAndSet(int expectReference, int newReference, int expectedStamp, int newStamp);
    int get(int* stampHolder);
    int getReference();
    int getStamp();
    void set(int newReference, int newStamp);
    bool weakCompareAndSet(int expectedReference, int newReference, int expectedStamp, int newStamp);
};
#endif // ATOMIC_STAMP_REFERENCE