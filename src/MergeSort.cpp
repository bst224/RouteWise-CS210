#pragma once

#include "Order.cpp"

#include <vector>

// Merge sort for a list of orders, by priority.
// Most urgent (priority 1) first. Ties go to the earlier deadline, then the lower ID.
// Always O(n log n) time and O(n) extra space. It is stable, so equal orders keep their order.

// True if a should come before b.
bool higherPriority(const Order* a, const Order* b) {
    if (a->priority != b->priority) {
        return a->priority < b->priority;
    }
    if (a->deadline != b->deadline) {
        return a->deadline < b->deadline;
    }
    return a->id < b->id;
}

// Merges the two sorted halves [left, mid] and [mid + 1, right].
void merge(std::vector<const Order*>& orders, int left, int mid, int right) {
    std::vector<const Order*> merged;
    merged.reserve(right - left + 1);

    int i = left;
    int j = mid + 1;
    while (i <= mid && j <= right) {
        // Take from the right half only if it is strictly better, so the sort stays stable
        if (higherPriority(orders[j], orders[i])) {
            merged.push_back(orders[j++]);
        } else {
            merged.push_back(orders[i++]);
        }
    }
    while (i <= mid) {
        merged.push_back(orders[i++]);
    }
    while (j <= right) {
        merged.push_back(orders[j++]);
    }

    for (int k = 0; k < static_cast<int>(merged.size()); k++) {
        orders[left + k] = merged[k];
    }
}

void mergeSort(std::vector<const Order*>& orders, int left, int right) {
    if (left >= right) {
        return;   // 0 or 1 item is already sorted
    }
    int mid = left + (right - left) / 2;
    mergeSort(orders, left, mid);
    mergeSort(orders, mid + 1, right);
    merge(orders, left, mid, right);
}

void sortByPriority(std::vector<const Order*>& orders) {
    mergeSort(orders, 0, static_cast<int>(orders.size()) - 1);
}
