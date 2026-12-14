#pragma once

#include <vector>

// One entry in the heap: a place and how far it is from the start.
struct HeapItem {
    double distance;
    int place;
};

// Binary min-heap stored in an array. The smallest distance is always at index 0.
// Dijkstra's algorithm uses it to pick the closest unvisited place next.
// push and pop are O(log n).
class MinHeap {
public:
    void push(const HeapItem& item) {
        items.push_back(item);
        siftUp(static_cast<int>(items.size()) - 1);
    }

    // Removes and returns the smallest item. Only call when not empty.
    HeapItem pop() {
        HeapItem smallest = items[0];
        items[0] = items.back();
        items.pop_back();
        if (!items.empty()) {
            siftDown(0);
        }
        return smallest;
    }

    bool isEmpty() const {
        return items.empty();
    }

    int size() const {
        return static_cast<int>(items.size());
    }

private:
    std::vector<HeapItem> items;

    void swapItems(int a, int b) {
        HeapItem temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    // Moves an item up until its parent is smaller.
    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (items[parent].distance <= items[index].distance) {
                return;
            }
            swapItems(parent, index);
            index = parent;
        }
    }

    // Moves an item down until both children are bigger.
    void siftDown(int index) {
        int count = static_cast<int>(items.size());
        while (true) {
            int left = 2 * index + 1;
            int right = left + 1;
            int smallest = index;
            if (left < count && items[left].distance < items[smallest].distance) {
                smallest = left;
            }
            if (right < count && items[right].distance < items[smallest].distance) {
                smallest = right;
            }
            if (smallest == index) {
                return;
            }
            swapItems(index, smallest);
            index = smallest;
        }
    }
};
