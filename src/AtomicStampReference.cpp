#include "AtomicStampReference.h"


bool AtomicStampedRef::attemptStamp(int expectReference, int newStamp) {
    StampedRef expected = stampRef.load();
    if (!(expected.ref == expectReference)) return false;
    StampedRef desired = {expectReference, newStamp};
    return stampRef.compare_exchange_weak(expected, desired);
}

bool AtomicStampedRef::compareAndSet(int expectReference, int newReference, int expectedStamp, int newStamp) {
    StampedRef expected = stampRef.load();
    if (expected.ref != expectReference || expected.stamp != expectedStamp) return false;
    StampedRef desired = {newReference, newStamp};
    return stampRef.compare_exchange_strong(expected, desired);
}

int AtomicStampedRef::get(int* stampHolder) {
    StampedRef tmp = stampRef.load();
    if (stampHolder) *stampHolder = int(tmp.stamp);
    return tmp.ref;
}

int AtomicStampedRef::getReference() {
    return stampRef.load().ref;
}

int AtomicStampedRef::getStamp() {
    return stampRef.load().stamp;
}

void AtomicStampedRef::set(int newReference, int newStamp) {
    StampedRef tmp;
    tmp.ref = newReference;
    tmp.stamp = newStamp;
    stampRef.store(tmp);
}

bool AtomicStampedRef::weakCompareAndSet(int expectedReference, int newReference, int expectedStamp, int newStamp) {
    StampedRef expected = stampRef.load();
    if (expected.ref != expectedReference || expected.stamp != expectedStamp) return false;
    StampedRef desired = {newReference, newStamp};
    return stampRef.compare_exchange_weak(expected, desired);
}