#pragma once

#include "LinkedList.cpp"
#include "Order.cpp"

#include <string>

// Handles everything to do with orders.
// The menu talks to this class instead of touching the data structures.
class DeliveryManager {
public:
    // Adds a new order and gives it the next free ID. Returns the new ID.
    int addOrder(const std::string& customer, const std::string& destination,
                 const std::string& product, int priority, const std::string& deadline) {
        Order order;
        order.id = nextId;
        order.customer = customer;
        order.destination = destination;
        order.product = product;
        order.priority = priority;
        order.deadline = deadline;

        orders.append(order);
        nextId++;
        return order.id;
    }

    // Adds an order that already has an ID (used for the sample data).
    // Returns false if that ID is already taken.
    bool addExistingOrder(const Order& order) {
        if (orders.findById(order.id) != nullptr) {
            return false;
        }
        orders.append(order);

        // Make sure new orders never reuse this ID
        if (order.id >= nextId) {
            nextId = order.id + 1;
        }
        return true;
    }

    const LinkedList& getOrders() const {
        return orders;
    }

    int countPending() const {
        int pending = 0;
        for (const LinkedList::Node* node = orders.getHead(); node != nullptr; node = node->next) {
            if (!node->data.delivered) {
                pending++;
            }
        }
        return pending;
    }

    int countDelivered() const {
        return orders.size() - countPending();
    }

private:
    LinkedList orders;
    int nextId = 1001;
};
