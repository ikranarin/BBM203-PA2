#include "MissionStack.h"
#include <new>     // for std::nothrow

MissionStack::MissionStack()
    : data(nullptr),
      capacity(0),
      top(-1) {
    resize(4);
}

MissionStack::MissionStack(int initialCapacity)
    : data(nullptr),
      capacity(0),
      top(-1) {
    if (initialCapacity < 1) {
        initialCapacity = 4;
    }
    resize(initialCapacity);
}

MissionStack::~MissionStack() {
    delete[] data;
}

bool MissionStack::isEmpty() const {
    return top == -1;
}

int MissionStack::size() const {
    return top + 1;
}

bool MissionStack::push(const Request& req) {
    // Grow the underlying array if the stack is full
    if (top + 1 == capacity) {
        int newCapacity = (capacity == 0 ? 1 : capacity * 2);
        if (!resize(newCapacity)) {
            return false; // allocation failed
        }
    }

    // Insert new element at the next top position
    data[++top] = req;
    return true;
}

bool MissionStack::pop(Request& outReq) {
    // Cannot pop from an empty stack
    if (isEmpty()) {
        return false;
    }

    // Return the current top element and move top down
    outReq = data[top--];
    return true;
}

bool MissionStack::peek(Request& outReq) const {
    // Read the top element without modifying the stack
    if (isEmpty()) {
        return false;
    }

    outReq = data[top];
    return true;
}

void MissionStack::clear() {
    top = -1;
}

bool MissionStack::resize(int newCapacity) {
    // Allocate a new array and copy existing elements
    if (newCapacity < size() || newCapacity < 1) {
        return false;
    }

    Request* newData = new (std::nothrow) Request[newCapacity];
    if (!newData) {
        return false; // allocation failed
    }

    // Preserve stack order from index 0 to top
    for (int i = 0; i <= top; ++i) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
    return true;
}
