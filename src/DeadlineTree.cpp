#pragma once

#include "Order.cpp"

#include <vector>

// AVL tree (a self-balancing binary search tree) of orders, sorted by deadline.
// Ties are broken by priority (more urgent first), then by ID,
// so every order has its own spot in the tree.
// After every insert and remove, rotations keep the two sides of each node
// within 1 level of each other, so insert, remove and search are always O(log n).
// An in-order traversal gives the orders in deadline order.
class DeadlineTree {
public:
    DeadlineTree() = default;

    ~DeadlineTree() {
        destroy(root);
    }

    DeadlineTree(const DeadlineTree&) = delete;
    DeadlineTree& operator=(const DeadlineTree&) = delete;

    void insert(Order* order) {
        root = insert(root, order);
        count++;
    }

    // Removes the order that has the same deadline, priority and ID as key.
    // (When an order is edited, the caller passes a copy of the old values.)
    bool remove(const Order& key) {
        bool removed = false;
        root = remove(root, key, removed);
        if (removed) {
            count--;
        }
        return removed;
    }

    // Returns the orders from earliest deadline to latest.
    std::vector<Order*> inOrder() const {
        std::vector<Order*> result;
        inOrder(root, result);
        return result;
    }

    // Returns every order that is due at or before this time, in order.
    // Skips whole branches that are past the time.
    std::vector<Order*> dueBy(const std::string& time) const {
        std::vector<Order*> result;
        dueBy(root, time, result);
        return result;
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }

    // Number of levels. An empty tree is 0.
    int height() const {
        return heightOf(root);
    }

private:
    struct Node {
        Order* order;
        Node* left;
        Node* right;
        int height;
    };

    Node* root = nullptr;
    int count = 0;

    // True if a should come before b in the tree.
    static bool comesBefore(const Order& a, const Order& b) {
        if (a.deadline != b.deadline) {
            return a.deadline < b.deadline;   // "HH:MM" strings sort like times
        }
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        return a.id < b.id;
    }

    static bool sameKey(const Order& a, const Order& b) {
        return a.deadline == b.deadline && a.priority == b.priority && a.id == b.id;
    }

    // ----- Balancing -----

    static int heightOf(const Node* node) {
        return node == nullptr ? 0 : node->height;
    }

    static void updateHeight(Node* node) {
        int left = heightOf(node->left);
        int right = heightOf(node->right);
        node->height = 1 + (left > right ? left : right);
    }

    // The left child moves up and the node becomes its right child.
    static Node* rotateRight(Node* node) {
        Node* newTop = node->left;
        node->left = newTop->right;
        newTop->right = node;
        updateHeight(node);
        updateHeight(newTop);
        return newTop;
    }

    // The right child moves up and the node becomes its left child.
    static Node* rotateLeft(Node* node) {
        Node* newTop = node->right;
        node->right = newTop->left;
        newTop->left = node;
        updateHeight(node);
        updateHeight(newTop);
        return newTop;
    }

    // Fixes a node whose sides differ by 2 levels. Returns the new top of this subtree.
    static Node* rebalance(Node* node) {
        updateHeight(node);
        int balance = heightOf(node->left) - heightOf(node->right);

        if (balance > 1) {                                   // left side too tall
            if (heightOf(node->left->left) < heightOf(node->left->right)) {
                node->left = rotateLeft(node->left);         // left-right case
            }
            return rotateRight(node);
        }
        if (balance < -1) {                                  // right side too tall
            if (heightOf(node->right->right) < heightOf(node->right->left)) {
                node->right = rotateRight(node->right);      // right-left case
            }
            return rotateLeft(node);
        }
        return node;
    }

    // ----- Insert and remove -----

    Node* insert(Node* node, Order* order) {
        if (node == nullptr) {
            return new Node{order, nullptr, nullptr, 1};
        }
        if (comesBefore(*order, *node->order)) {
            node->left = insert(node->left, order);
        } else {
            node->right = insert(node->right, order);
        }
        return rebalance(node);
    }

    Node* remove(Node* node, const Order& key, bool& removed) {
        if (node == nullptr) {
            return nullptr;   // not found
        }

        if (!sameKey(key, *node->order)) {
            if (comesBefore(key, *node->order)) {
                node->left = remove(node->left, key, removed);
            } else {
                node->right = remove(node->right, key, removed);
            }
            return rebalance(node);
        }

        removed = true;

        // Zero or one child: the child takes this spot
        if (node->left == nullptr || node->right == nullptr) {
            Node* child = node->left != nullptr ? node->left : node->right;
            delete node;
            return child;
        }

        // Two children: copy in the smallest order from the right side,
        // then remove that order from the right side.
        Node* smallest = node->right;
        while (smallest->left != nullptr) {
            smallest = smallest->left;
        }
        node->order = smallest->order;
        bool ignored = false;
        node->right = remove(node->right, *smallest->order, ignored);
        return rebalance(node);
    }

    // ----- Walking the tree -----

    void inOrder(Node* node, std::vector<Order*>& result) const {
        if (node == nullptr) {
            return;
        }
        inOrder(node->left, result);
        result.push_back(node->order);
        inOrder(node->right, result);
    }

    void dueBy(Node* node, const std::string& time, std::vector<Order*>& result) const {
        if (node == nullptr) {
            return;
        }
        dueBy(node->left, time, result);
        if (node->order->deadline <= time) {
            result.push_back(node->order);
            dueBy(node->right, time, result);
        }
        // If this order is past the time, everything to its right is too
    }

    void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
};
