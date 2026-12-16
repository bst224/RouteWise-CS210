#pragma once

#include "Order.cpp"

#include <cctype>
#include <random>
#include <string>
#include <vector>

// Treap of orders, sorted by customer name. A treap is a tree and a heap in one:
//   - by customer name it is a binary search tree (smaller names go left)
//   - by a random number in each node it is a max-heap (the biggest is on top)
// The random numbers keep the tree balanced on average, so insert, remove
// and search are O(log n) on average without storing any heights.
// Upper and lower case count as the same, and customers with the same name are sorted by ID.
class CustomerTreap {
public:
    CustomerTreap() = default;

    ~CustomerTreap() {
        destroy(root);
    }

    CustomerTreap(const CustomerTreap&) = delete;
    CustomerTreap& operator=(const CustomerTreap&) = delete;

    void insert(Order* order) {
        root = insert(root, order);
        count++;
    }

    // Removes the order that has the same customer name and ID as key.
    bool remove(const Order& key) {
        bool removed = false;
        root = remove(root, key, removed);
        if (removed) {
            count--;
        }
        return removed;
    }

    // Returns every order whose customer name starts with this text, in name order.
    // Skips the branches that can't have a match.
    std::vector<const Order*> findByName(const std::string& text) const {
        std::vector<const Order*> result;
        findByName(root, lowerCase(text), result);
        return result;
    }

    int size() const {
        return count;
    }

    // Number of levels. An empty treap is 0.
    int height() const {
        return height(root);
    }

    // True if no node has a bigger random number than its parent. Used by the tests.
    bool isHeap() const {
        return isHeap(root);
    }

private:
    struct Node {
        Order* order;
        unsigned int heapPriority;   // random, not the same thing as the order's priority
        Node* left;
        Node* right;
    };

    Node* root = nullptr;
    int count = 0;
    std::mt19937 random;   // same numbers every run, so the results can be repeated

    static std::string lowerCase(std::string text) {
        for (char& letter : text) {
            letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
        }
        return text;
    }

    // True if a should come before b in the tree.
    static bool comesBefore(const Order& a, const Order& b) {
        std::string nameA = lowerCase(a.customer);
        std::string nameB = lowerCase(b.customer);
        if (nameA != nameB) {
            return nameA < nameB;
        }
        return a.id < b.id;
    }

    // The left child moves up and the node becomes its right child.
    static Node* rotateRight(Node* node) {
        Node* newTop = node->left;
        node->left = newTop->right;
        newTop->right = node;
        return newTop;
    }

    // The right child moves up and the node becomes its left child.
    static Node* rotateLeft(Node* node) {
        Node* newTop = node->right;
        node->right = newTop->left;
        newTop->left = node;
        return newTop;
    }

    // Adds the order like a normal BST, then rotates it up while its random number is bigger.
    Node* insert(Node* node, Order* order) {
        if (node == nullptr) {
            return new Node{order, static_cast<unsigned int>(random()), nullptr, nullptr};
        }
        if (comesBefore(*order, *node->order)) {
            node->left = insert(node->left, order);
            if (node->left->heapPriority > node->heapPriority) {
                return rotateRight(node);
            }
        } else {
            node->right = insert(node->right, order);
            if (node->right->heapPriority > node->heapPriority) {
                return rotateLeft(node);
            }
        }
        return node;
    }

    // Finds the order, rotates it down until a side is empty, then takes it out.
    Node* remove(Node* node, const Order& key, bool& removed) {
        if (node == nullptr) {
            return nullptr;
        }
        if (comesBefore(key, *node->order)) {
            node->left = remove(node->left, key, removed);
            return node;
        }
        if (comesBefore(*node->order, key)) {
            node->right = remove(node->right, key, removed);
            return node;
        }

        // Found it. With 0 or 1 children, the child (or nothing) takes its place.
        if (node->left == nullptr || node->right == nullptr) {
            Node* child = node->left != nullptr ? node->left : node->right;
            delete node;
            removed = true;
            return child;
        }

        // With 2 children, the one with the bigger random number moves up
        if (node->left->heapPriority > node->right->heapPriority) {
            node = rotateRight(node);
            node->right = remove(node->right, key, removed);
        } else {
            node = rotateLeft(node);
            node->left = remove(node->left, key, removed);
        }
        return node;
    }

    static void findByName(const Node* node, const std::string& text, std::vector<const Order*>& result) {
        if (node == nullptr) {
            return;
        }
        // Compare only the start of the name, so "cust" matches "Customer A"
        std::string start = lowerCase(node->order->customer).substr(0, text.size());
        if (start >= text) {
            findByName(node->left, text, result);
        }
        if (start == text) {
            result.push_back(node->order);
        }
        if (start <= text) {
            findByName(node->right, text, result);
        }
    }

    static int height(const Node* node) {
        if (node == nullptr) {
            return 0;
        }
        int left = height(node->left);
        int right = height(node->right);
        return 1 + (left > right ? left : right);
    }

    static bool isHeap(const Node* node) {
        if (node == nullptr) {
            return true;
        }
        for (const Node* child : {node->left, node->right}) {
            if (child != nullptr && child->heapPriority > node->heapPriority) {
                return false;
            }
        }
        return isHeap(node->left) && isHeap(node->right);
    }

    static void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
};
