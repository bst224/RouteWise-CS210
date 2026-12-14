#pragma once

#include "Order.cpp"

// One change that can be undone.
struct UndoAction {
    enum Type { ADD, EDIT, DELETE };

    Type type;
    Order before;   // ADD: the new order, EDIT: old values, DELETE: the deleted order
};

// Stack of recent changes, built as a linked list.
// The newest change is on top, so undo always reverses the latest one first.
// push, pop and peek are all O(1).
class UndoStack {
public:
    UndoStack() = default;

    ~UndoStack() {
        while (!isEmpty()) {
            pop();
        }
    }

    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    void push(const UndoAction& action) {
        top = new Node{action, top};
        count++;
    }

    // Removes and returns the newest change. Only call when not empty.
    UndoAction pop() {
        Node* old = top;
        UndoAction action = old->action;
        top = old->next;
        delete old;
        count--;
        return action;
    }

    // Looks at the newest change without removing it. Only call when not empty.
    const UndoAction& peek() const {
        return top->action;
    }

    bool isEmpty() const {
        return top == nullptr;
    }

    int size() const {
        return count;
    }

private:
    struct Node {
        UndoAction action;
        Node* next;
    };

    Node* top = nullptr;
    int count = 0;
};
