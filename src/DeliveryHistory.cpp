#pragma once

#include "Order.cpp"

#include <vector>

// B-tree of delivered orders, sorted by ID.
// Each node holds up to 3 orders and has up to 4 children (a 2-3-4 tree).
// Every leaf is on the same level, so insert and search are always O(log n).
// B-trees keep several records in each node, so the tree stays short. That makes
// them a good fit for records that only grow, like a delivery history.
// It keeps its own copy of each order, so a record stays even if the order is deleted.
// Records are never removed, so there is no remove function.
class DeliveryHistory {
public:
    DeliveryHistory() = default;

    ~DeliveryHistory() {
        destroy(root);
    }

    DeliveryHistory(const DeliveryHistory&) = delete;
    DeliveryHistory& operator=(const DeliveryHistory&) = delete;

    // Adds a delivered order. Returns false if this ID is already in the history.
    bool insert(const Order& order) {
        if (find(order.id) != nullptr) {
            return false;
        }
        if (root == nullptr) {
            root = new Node;
        }

        // A full root splits first. This is the only way the tree gets taller.
        if (root->count == MAX_ORDERS) {
            Node* newRoot = new Node;
            newRoot->children[0] = root;
            root = newRoot;
            splitChild(root, 0);
        }

        // Go down to a leaf, splitting full nodes on the way so there is always room
        Node* node = root;
        while (!node->isLeaf()) {
            int i = position(node, order.id);
            if (node->children[i]->count == MAX_ORDERS) {
                splitChild(node, i);
                i = position(node, order.id);   // an order moved up, so check again
            }
            node = node->children[i];
        }

        // Shift the bigger orders over and put the new one in its spot
        int spot = position(node, order.id);
        for (int i = node->count; i > spot; i--) {
            node->orders[i] = node->orders[i - 1];
        }
        node->orders[spot] = order;
        node->count++;
        total++;
        return true;
    }

    // Finds a delivered order by ID. Returns nullptr if it isn't in the history.
    const Order* find(int id) const {
        const Node* node = root;
        while (node != nullptr) {
            int i = position(node, id);
            if (i < node->count && node->orders[i].id == id) {
                return &node->orders[i];
            }
            node = node->children[i];   // nullptr if this is a leaf
        }
        return nullptr;
    }

    // Returns every delivered order, from lowest ID to highest.
    // The pointers are good until the next insert.
    std::vector<const Order*> inOrder() const {
        std::vector<const Order*> result;
        inOrder(root, result);
        return result;
    }

    int size() const {
        return total;
    }

    bool isEmpty() const {
        return total == 0;
    }

    // Number of levels. An empty tree is 0.
    int height() const {
        int levels = 0;
        for (const Node* node = root; node != nullptr; node = node->children[0]) {
            levels++;
        }
        return levels;
    }

private:
    static constexpr int MAX_ORDERS = 3;

    struct Node {
        Order orders[MAX_ORDERS];
        Node* children[MAX_ORDERS + 1] = {};
        int count = 0;

        bool isLeaf() const {
            return children[0] == nullptr;
        }
    };

    Node* root = nullptr;
    int total = 0;

    // Index of the first order in this node with an ID of at least id.
    // It is also the index of the child to go down to.
    static int position(const Node* node, int id) {
        int i = 0;
        while (i < node->count && node->orders[i].id < id) {
            i++;
        }
        return i;
    }

    // Splits a full child into two nodes. Its middle order moves up into the parent.
    static void splitChild(Node* parent, int index) {
        Node* left = parent->children[index];
        Node* right = new Node;

        // The last order and the last two children go to the new node
        right->orders[0] = left->orders[2];
        right->children[0] = left->children[2];
        right->children[1] = left->children[3];
        right->count = 1;
        left->children[2] = nullptr;
        left->children[3] = nullptr;
        left->count = 1;

        // Make room in the parent
        for (int i = parent->count; i > index; i--) {
            parent->orders[i] = parent->orders[i - 1];
            parent->children[i + 1] = parent->children[i];
        }
        parent->orders[index] = left->orders[1];
        parent->children[index + 1] = right;
        parent->count++;
    }

    static void inOrder(const Node* node, std::vector<const Order*>& result) {
        if (node == nullptr) {
            return;
        }
        for (int i = 0; i < node->count; i++) {
            inOrder(node->children[i], result);
            result.push_back(&node->orders[i]);
        }
        inOrder(node->children[node->count], result);
    }

    static void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }
        for (Node* child : node->children) {
            destroy(child);
        }
        delete node;
    }
};
