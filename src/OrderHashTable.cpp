#pragma once

#include "Order.cpp"

#include <vector>

// Hash table that finds an order by ID.
// Uses separate chaining: each bucket is a small linked list of entries.
// It stores pointers to the orders that live in the LinkedList.
// Average O(1) insert, find and remove.
class OrderHashTable {
public:
    explicit OrderHashTable(int startBuckets = 11) {
        buckets.assign(startBuckets, nullptr);
    }

    ~OrderHashTable() {
        clear();
    }

    OrderHashTable(const OrderHashTable&) = delete;
    OrderHashTable& operator=(const OrderHashTable&) = delete;

    // Adds an order. Returns false if the ID is already in the table.
    bool insert(Order* order) {
        if (find(order->id) != nullptr) {
            return false;
        }

        // Keep the chains short: grow when the table gets 75% full
        if ((count + 1) * 4 > static_cast<int>(buckets.size()) * 3) {
            rehash(static_cast<int>(buckets.size()) * 2 + 1);
        }

        int index = hash(order->id);
        buckets[index] = new Entry{order->id, order, buckets[index]};
        count++;
        return true;
    }

    // Returns the order with this ID, or nullptr if not found.
    Order* find(int id) const {
        for (Entry* entry = buckets[hash(id)]; entry != nullptr; entry = entry->next) {
            if (entry->id == id) {
                return entry->order;
            }
        }
        return nullptr;
    }

    // Removes the order with this ID. Returns false if it wasn't there.
    bool remove(int id) {
        int index = hash(id);
        Entry* previous = nullptr;
        Entry* current = buckets[index];

        while (current != nullptr && current->id != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) {
            return false;
        }

        if (previous == nullptr) {
            buckets[index] = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
        count--;
        return true;
    }

    int size() const {
        return count;
    }

    int bucketCount() const {
        return static_cast<int>(buckets.size());
    }

    void clear() {
        for (Entry*& head : buckets) {
            while (head != nullptr) {
                Entry* next = head->next;
                delete head;
                head = next;
            }
        }
        count = 0;
    }

private:
    struct Entry {
        int id;
        Order* order;
        Entry* next;
    };

    std::vector<Entry*> buckets;
    int count = 0;

    int hash(int id) const {
        int size = static_cast<int>(buckets.size());
        return ((id % size) + size) % size;   // works for negative IDs too
    }

    // Moves every entry into a bigger bucket array. O(n)
    void rehash(int newSize) {
        std::vector<Entry*> old = buckets;
        buckets.assign(newSize, nullptr);

        for (Entry* head : old) {
            while (head != nullptr) {
                Entry* next = head->next;
                int index = hash(head->id);
                head->next = buckets[index];
                buckets[index] = head;
                head = next;
            }
        }
    }
};
