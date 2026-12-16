#pragma once

#include "BinarySearch.cpp"
#include "CustomerTreap.cpp"
#include "DeadlineTree.cpp"
#include "DeliveryHistory.cpp"
#include "LinkedList.cpp"
#include "MergeSort.cpp"
#include "Order.cpp"
#include "OrderHashTable.cpp"
#include "UndoStack.cpp"

#include <string>
#include <vector>

// Handles everything to do with orders.
// The menu talks to this class instead of touching the data structures.
// Every order lives in the linked list. The hash table, the deadline tree and the
// customer treap only hold pointers to it, and this class keeps all four in sync.
// The delivery history is separate: it keeps its own copy of each delivered order.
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

        store(order);
        nextId++;
        undoStack.push({UndoAction::ADD, order});
        return order.id;
    }

    // Adds an order that already has an ID (used for the sample data).
    // Returns false if that ID is already taken. This can't be undone.
    bool addExistingOrder(const Order& order) {
        if (table.find(order.id) != nullptr) {
            return false;
        }
        store(order);

        // Make sure new orders never reuse this ID
        if (order.id >= nextId) {
            nextId = order.id + 1;
        }
        return true;
    }

    // Finds an order by ID using the hash table. Returns nullptr if not found.
    const Order* findOrder(int id) const {
        return table.find(id);
    }

    // Finds orders by customer name, or the start of it, using the treap.
    std::vector<const Order*> findByCustomer(const std::string& name) const {
        return customers.findByName(name);
    }

    // Replaces an order's details with the ones in updated (the ID stays the same).
    // Returns false if there is no order with this ID.
    bool editOrder(int id, const Order& updated) {
        Order* order = table.find(id);
        if (order == nullptr) {
            return false;
        }
        Order before = *order;
        replaceDetails(order, updated);
        undoStack.push({UndoAction::EDIT, before});
        return true;
    }

    // Deletes an order. Returns false if there is no order with this ID.
    bool deleteOrder(int id) {
        Order* order = table.find(id);
        if (order == nullptr) {
            return false;
        }
        Order before = *order;
        unstore(id);
        undoStack.push({UndoAction::DELETE, before});
        return true;
    }

    // Reverses the last add, edit or delete.
    // Returns a short message about what was undone, or "" if there was nothing to undo.
    std::string undo() {
        if (undoStack.isEmpty()) {
            return "";
        }
        UndoAction action = undoStack.pop();
        std::string id = "#" + std::to_string(action.before.id);

        switch (action.type) {
            case UndoAction::ADD:
                unstore(action.before.id);
                return "Removed the order that was added (" + id + ").";
            case UndoAction::EDIT:
                replaceDetails(table.find(action.before.id), action.before);
                return "Put back the old details of order " + id + ".";
            case UndoAction::DELETE:
                store(action.before);
                return "Brought back deleted order " + id + ".";
        }
        return "";
    }

    bool canUndo() const {
        return !undoStack.isEmpty();
    }

    // Orders from earliest deadline to latest, using the tree. O(n)
    std::vector<Order*> ordersByDeadline() const {
        return tree.inOrder();
    }

    // Orders from most urgent to least, using merge sort. O(n log n)
    std::vector<const Order*> ordersByPriority() const {
        std::vector<const Order*> result;
        for (const LinkedList::Node* node = orders.getHead(); node != nullptr; node = node->next) {
            result.push_back(&node->data);
        }
        sortByPriority(result);
        return result;
    }

    // Only the orders with this priority. Binary search finds where they start and end
    // in the sorted list, so the other orders are skipped.
    std::vector<const Order*> ordersWithPriority(int priority) const {
        std::vector<const Order*> sorted = ordersByPriority();
        int start = firstWithPriority(sorted, priority);
        int end = firstWithPriority(sorted, priority + 1);
        return std::vector<const Order*>(sorted.begin() + start, sorted.begin() + end);
    }

    // Towns that still have pending orders, each one once, in the order the orders came in.
    std::vector<std::string> pendingTowns() const {
        std::vector<std::string> towns;
        for (const LinkedList::Node* node = orders.getHead(); node != nullptr; node = node->next) {
            if (!node->data.delivered && !contains(towns, node->data.destination)) {
                towns.push_back(node->data.destination);
            }
        }
        return towns;
    }

    // Marks every pending order going to this town as delivered and saves it in the
    // delivery history. Returns how many there were.
    int markDeliveredAt(const std::string& town) {
        int marked = 0;
        for (Order* order : tree.inOrder()) {
            if (order->destination == town && !order->delivered) {
                order->delivered = true;
                history.insert(*order);
                marked++;
            }
        }
        return marked;
    }

    const DeliveryHistory& getHistory() const {
        return history;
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
    OrderHashTable table;
    DeadlineTree tree;
    CustomerTreap customers;
    DeliveryHistory history;
    UndoStack undoStack;
    int nextId = 1001;

    static bool contains(const std::vector<std::string>& list, const std::string& text) {
        for (const std::string& item : list) {
            if (item == text) {
                return true;
            }
        }
        return false;
    }

    // Puts an order into the list, the table and both trees.
    void store(const Order& order) {
        Order* stored = orders.append(order);
        table.insert(stored);
        tree.insert(stored);
        customers.insert(stored);
    }

    // Takes an order out of the same four places. The trees go first,
    // because they need the order's values to find it.
    void unstore(int id) {
        Order* order = table.find(id);
        tree.remove(*order);
        customers.remove(*order);
        table.remove(id);
        orders.removeById(id);
    }

    // Copies new details into an order and moves it to its new spot in both trees.
    // The delivered status stays as it is, so undoing an edit can't undo a delivery.
    void replaceDetails(Order* order, const Order& details) {
        tree.remove(*order);
        customers.remove(*order);
        order->customer = details.customer;
        order->destination = details.destination;
        order->product = details.product;
        order->priority = details.priority;
        order->deadline = details.deadline;
        tree.insert(order);
        customers.insert(order);
    }
};
