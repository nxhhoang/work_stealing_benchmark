#include <atomic>
#include <cstdint>
#include <iostream>

template<typename T>
class AtomicStampedReference {
    static_assert(sizeof(T) <= 4, "T must fit in 32 bits");

private:
    std::atomic<uint64_t> data;

    static uint64_t pack(T ref, int stamp) {
        return (uint64_t(uint32_t(stamp)) << 32) | uint32_t(ref);
    }

    static T unpackRef(uint64_t raw) {
        return T(uint32_t(raw));
    }

    static int unpackStamp(uint64_t raw) {
        return int(uint32_t(raw >> 32));
    }

public:
    AtomicStampedReference(T initialRef, int initialStamp) {
        data.store(pack(initialRef, initialStamp));
    }

    T get(int* stampHolder) {
        uint64_t raw = data.load();
        if (stampHolder) *stampHolder = unpackStamp(raw);
        return unpackRef(raw);
    }

    T getReference() {
        return unpackRef(data.load());
    }

    int getStamp() {
        return unpackStamp(data.load());
    }

    void set(T newRef, int newStamp) {
        data.store(pack(newRef, newStamp));
    }

    bool attemptStamp(T expectedRef, int newStamp) {
        uint64_t old = data.load();
        if (unpackRef(old) != expectedRef) return false;
        uint64_t desired = pack(expectedRef, newStamp);
        if (data.compare_exchange_weak(old, desired)) return true;
    }

    bool compareAndSet(T expectedRef, T newRef, int expectedStamp, int newStamp) {
        uint64_t expected = pack(expectedRef, expectedStamp);
        uint64_t desired = pack(newRef, newStamp);
        return data.compare_exchange_strong(expected, desired);
    }

    bool weakCompareAndSet(T expectedRef, T newRef, int expectedStamp, int newStamp) {
        uint64_t expected = pack(expectedRef, expectedStamp);
        uint64_t desired = pack(newRef, newStamp);
        return data.compare_exchange_weak(expected, desired);
    }
};
