#pragma once

#include "Order.cpp"

#include <vector>

// Binary search on a list of orders that is already sorted by priority.
// Returns the index of the first order with this priority or a less urgent one.
// If there isn't one, returns the size of the list.
// Cuts the search area in half every step, so it is O(log n).
int firstWithPriority(const std::vector<const Order*>& sorted, int priority) {
    int low = 0;
    int high = static_cast<int>(sorted.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (sorted[mid]->priority < priority) {
            low = mid + 1;   // the answer is to the right of mid
        } else {
            high = mid;      // mid could be the answer, so keep it
        }
    }
    return low;
}
