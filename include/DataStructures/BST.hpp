#ifndef CUSTOM_STL_BST_HPP
#define CUSTOM_STL_BST_HPP

#include <stdexcept>
#include <cstddef>
#include <utility>

namespace CustomSTL {

template <typename K, typename V>
class BST {
private:
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;
        Node(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    size_t size;

    void clearImpl(Node* node) {
        if (node) {
            clearImpl(node->left);
            clearImpl(node->right);
            delete node;
        }
    }

    // Deep-copy helper for copy constructor
    Node* copyImpl(const Node* node) {
        if (!node) return nullptr;
        Node* newNode = new Node(node->key, node->value);
        newNode->left = copyImpl(node->left);
        newNode->right = copyImpl(node->right);
        return newNode;
    }

    Node* insertImpl(Node* node, const K& key, const V& value) {
        if (!node) {
            size++;
            return new Node(key, value);
        }
        if (key < node->key) {
            node->left = insertImpl(node->left, key, value);
        } else if (key > node->key) {
            node->right = insertImpl(node->right, key, value);
        } else {
            node->value = value; // Update value if key exists
        }
        return node;
    }

    Node* findMin(Node* node) {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    Node* removeImpl(Node* node, const K& key) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = removeImpl(node->left, key);
        } else if (key > node->key) {
            node->right = removeImpl(node->right, key);
        } else {
            // Node to delete found
            if (!node->left && !node->right) {
                delete node;
                size--;
                return nullptr;
            } else if (!node->left) {
                Node* temp = node->right;
                delete node;
                size--;
                return temp;
            } else if (!node->right) {
                Node* temp = node->left;
                delete node;
                size--;
                return temp;
            } else {
                // Two children: get inorder successor (smallest in the right subtree)
                Node* temp = findMin(node->right);
                node->key = temp->key;
                node->value = temp->value;
                node->right = removeImpl(node->right, temp->key);
            }
        }
        return node;
    }

    const Node* searchImpl(const Node* node, const K& key) const {
        if (!node || node->key == key) return node;
        if (key < node->key) return searchImpl(node->left, key);
        return searchImpl(node->right, key);
    }

    // Non-const overload for mutable search
    Node* searchImpl(Node* node, const K& key) {
        if (!node || node->key == key) return node;
        if (key < node->key) return searchImpl(node->left, key);
        return searchImpl(node->right, key);
    }

public:
    BST() : root(nullptr), size(0) {}

    ~BST() {
        clear();
    }

    // Deep-copy constructor
    BST(const BST& other) : root(copyImpl(other.root)), size(other.size) {}

    // Copy assignment via copy-and-swap
    BST& operator=(const BST& other) {
        if (this != &other) {
            BST tmp(other);
            swap(tmp);
        }
        return *this;
    }

    // Move constructor
    BST(BST&& other) noexcept : root(other.root), size(other.size) {
        other.root = nullptr;
        other.size = 0;
    }

    // Move assignment
    BST& operator=(BST&& other) noexcept {
        if (this != &other) {
            clear();
            root = other.root;
            size = other.size;
            other.root = nullptr;
            other.size = 0;
        }
        return *this;
    }

    void swap(BST& other) noexcept {
        std::swap(root, other.root);
        std::swap(size, other.size);
    }

    void insert(const K& key, const V& value) {
        root = insertImpl(root, key, value);
    }

    void remove(const K& key) {
        root = removeImpl(root, key);
    }

    const V& search(const K& key) const {
        const Node* result = searchImpl(root, key);
        if (!result) throw std::out_of_range("Key not found in BST");
        return result->value;
    }

    V& search(const K& key) {
        Node* result = searchImpl(root, key);
        if (!result) throw std::out_of_range("Key not found in BST");
        return result->value;
    }

    void clear() {
        clearImpl(root);
        root = nullptr;
        size = 0;
    }

    size_t getSize() const noexcept { return size; }
    bool isEmpty() const noexcept { return size == 0; }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_BST_HPP
