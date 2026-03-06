#include "RequestQueue.h"
#include <new> // for std::nothrow

RequestQueue::RequestQueue()
    : data(nullptr),
      capacity(0),
      front(0),
      rear(0),
      count(0) {
    // start with a small default capacity
    resize(4);
}

RequestQueue::RequestQueue(int initialCapacity)
    : data(nullptr),
      capacity(0),
      front(0),
      rear(0),
      count(0) {
    if (initialCapacity < 1) {
        initialCapacity = 4;
    }
    resize(initialCapacity);
}

RequestQueue::~RequestQueue() {
    delete[] data;
}

bool RequestQueue::isEmpty() const {
    return count == 0;
}

bool RequestQueue::isFull() const {
    return count == capacity;
}

int RequestQueue::size() const {
    return count;
}

int RequestQueue::nextIndex(int idx) const {
    if (capacity == 0) return 0;
    return (idx + 1) % capacity;
}

bool RequestQueue::enqueue(const Request& req) {
    // Enqueue at rear, resizing if the underlying array is full
    if (isFull()) {
        int newCap = (capacity == 0 ? 1 : capacity * 2);
        if (!resize(newCap)) {
            return false; // allocation failed
        }
    }

    data[rear] = req;
    rear = nextIndex(rear);
    ++count;
    return true;
}

bool RequestQueue::dequeue(Request& outReq) {
    // Dequeue from front in FIFO order
    if (isEmpty()) {
        return false;
    }

    outReq = data[front];
    front = nextIndex(front);
    --count;
    return true;
}

bool RequestQueue::peek(Request& outReq) const {
    // Read the front element without removing it
    if (isEmpty()) {
        return false;
    }

    outReq = data[front];
    return true;
}

void RequestQueue::clear() {
    front = 0;
    rear = 0;
    count = 0;
}

bool RequestQueue::removeById(const std::string& id) {
    // Rebuild the queue, skipping the first element that matches the given id
    if (isEmpty()) {
        return false;
    }

    bool removed = false;
    int originalCount = count;

    for (int i = 0; i < originalCount; ++i) {
        Request current;
        dequeue(current);

        if (!removed && current.getId() == id) {
            // Skip this element (effectively removing it)
            removed = true;
        } else {
            enqueue(current);
        }
    }

    return removed;
}

bool RequestQueue::resize(int newCapacity) {
    // Allocate a new array and copy elements in logical queue order
    if (newCapacity < count || newCapacity < 1) {
        return false;
    }

    Request* newData = new (std::nothrow) Request[newCapacity];
    if (!newData) {
        return false;
    }

    // Copy existing elements to the new array starting from index 0
    if (count > 0 && capacity > 0) {
        for (int i = 0; i < count; ++i) {
            int idx = (front + i) % capacity;
            newData[i] = data[idx];
        }
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
    front = 0;
    rear = count; // next insertion position after the last valid element

    return true;
}
