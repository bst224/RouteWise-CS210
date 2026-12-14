#pragma once

#include "Order.cpp"

// Singly linked list that stores every order.
// Keeps a tail pointer so adding to the end is O(1).
class LinkedList {
public:
    struct Node {
        Order data;
        Node* next;
    };

    LinkedList() = default;

    ~LinkedList() {
        clear();
    }

    // The list owns its nodes, so copying is turned off.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Adds an order to the end and returns a pointer to the stored copy. O(1)
    // The pointer stays valid until that order is removed.
    Order* append(const Order& order) {
        Node* node = new Node{order, nullptr};
        if (head == nullptr) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
        return &node->data;
    }

    // Removes the order with this id. Returns false if it isn't in the list. O(n)
    bool removeById(int id) {
        Node* previous = nullptr;
        Node* current = head;

        while (current != nullptr && current->data.id != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) {
            return false;
        }

        // Unlink the node
        if (previous == nullptr) {
            head = current->next;
        } else {
            previous->next = current->next;
        }
        if (current == tail) {
            tail = previous;
        }

        delete current;
        count--;
        return true;
    }

    // Returns the order with this id, or nullptr if not found. O(n)
    Order* findById(int id) {
        for (Node* current = head; current != nullptr; current = current->next) {
            if (current->data.id == id) {
                return &current->data;
            }
        }
        return nullptr;
    }

    // First node, for walking through the list.
    const Node* getHead() const {
        return head;
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

private:
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;
};
