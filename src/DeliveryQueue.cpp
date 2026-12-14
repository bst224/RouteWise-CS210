#pragma once

#include <string>
#include <vector>

// Queue of the driver's stops, built as a linked list.
// The front is the next stop. Stops are added at the back and taken from the front (FIFO).
// enqueue, dequeue and peek are all O(1).
class DeliveryQueue {
public:
    DeliveryQueue() = default;

    ~DeliveryQueue() {
        clear();
    }

    DeliveryQueue(const DeliveryQueue&) = delete;
    DeliveryQueue& operator=(const DeliveryQueue&) = delete;

    void enqueue(const std::string& stop) {
        Node* node = new Node{stop, nullptr};
        if (back == nullptr) {
            front = node;
        } else {
            back->next = node;
        }
        back = node;
        count++;
    }

    // Removes and returns the next stop. Only call when not empty.
    std::string dequeue() {
        Node* old = front;
        std::string stop = old->stop;
        front = old->next;
        if (front == nullptr) {
            back = nullptr;
        }
        delete old;
        count--;
        return stop;
    }

    // The next stop, without removing it. Only call when not empty.
    const std::string& peek() const {
        return front->stop;
    }

    // All stops from front to back, for printing. O(n)
    std::vector<std::string> stops() const {
        std::vector<std::string> result;
        for (Node* node = front; node != nullptr; node = node->next) {
            result.push_back(node->stop);
        }
        return result;
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    int size() const {
        return count;
    }

    void clear() {
        while (!isEmpty()) {
            dequeue();
        }
    }

private:
    struct Node {
        std::string stop;
        Node* next;
    };

    Node* front = nullptr;
    Node* back = nullptr;
    int count = 0;
};
