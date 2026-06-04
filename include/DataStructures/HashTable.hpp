#ifndef CUSTOM_STL_HASHTABLE_HPP
#define CUSTOM_STL_HASHTABLE_HPP

#include <stdexcept>
#include <cstddef>
#include <functional>
#include "Vector.hpp"
#include "SinglyLinkedList.hpp"

namespace CustomSTL {

template <typename K, typename V>
class HashTable {
private:
    struct HashNode {
        K key;
        V value;
        HashNode(const K& k, const V& v) : key(k), value(v) {}
    };

    Vector<SinglyLinkedList<HashNode>> table;
    size_t size;
    size_t capacity;

    size_t hashFunction(const K& key) const {
        if (capacity == 0) return 0;
        return std::hash<K>{}(key) % capacity;
    }

    void rehash() {
        size_t oldCapacity = capacity;
        capacity *= 2;
        Vector<SinglyLinkedList<HashNode>> newTable;
        for (size_t i = 0; i < capacity; ++i) {
            newTable.push_back(SinglyLinkedList<HashNode>());
        }

        for (size_t i = 0; i < oldCapacity; ++i) {
            SinglyLinkedList<HashNode>& list = table[i];
            while (!list.isEmpty()) {
                HashNode node = std::move(list.front());
                list.pop_front();
                
                size_t newIndex = std::hash<K>{}(node.key) % capacity;
                newTable[newIndex].push_back(std::move(node));
            }
        }
        table = std::move(newTable);
    }

public:
    HashTable(size_t initialCapacity = 16) : size(0), capacity(initialCapacity) {
        for (size_t i = 0; i < capacity; ++i) {
            table.push_back(SinglyLinkedList<HashNode>());
        }
    }

    // Deep-copy constructor
    HashTable(const HashTable& other) : table(other.table), size(other.size), capacity(other.capacity) {}

    // Copy assignment via copy-and-swap
    HashTable& operator=(const HashTable& other) {
        if (this != &other) {
            HashTable tmp(other);
            swap(tmp);
        }
        return *this;
    }

    // Move constructor
    HashTable(HashTable&& other) noexcept : table(std::move(other.table)), size(other.size), capacity(other.capacity) {
        other.size = 0;
        other.capacity = 0;
    }

    // Move assignment
    HashTable& operator=(HashTable&& other) noexcept {
        if (this != &other) {
            table = std::move(other.table);
            size = other.size;
            capacity = other.capacity;
            other.size = 0;
            other.capacity = 0;
        }
        return *this;
    }

    void insert(const K& key, const V& value) {
        if (capacity == 0) {
            capacity = 16;
            for (size_t i = 0; i < capacity; ++i) {
                table.push_back(SinglyLinkedList<HashNode>());
            }
        } else if ((float)size / capacity >= 0.75f) {
            rehash();
        }

        size_t index = hashFunction(key);
        SinglyLinkedList<HashNode>& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if ((*it).key == key) {
                (*it).value = value;
                return;
            }
        }
        
        list.push_front(HashNode(key, value));
        size++;
    }

    void remove(const K& key) {
        if (capacity == 0) throw std::out_of_range("Key not found in HashTable");
        size_t index = hashFunction(key);
        SinglyLinkedList<HashNode>& list = table[index];
        
        SinglyLinkedList<HashNode> temp;
        bool found = false;
        while (!list.isEmpty()) {
            HashNode node = std::move(list.front());
            list.pop_front();
            if (node.key == key) {
                found = true;
                size--;
            } else {
                temp.push_front(node);
            }
        }
        
        while (!temp.isEmpty()) {
            list.push_front(temp.front());
            temp.pop_front();
        }
        
        if (!found) throw std::out_of_range("Key not found in HashTable");
    }

    bool contains(const K& key) const {
        if (capacity == 0) return false;
        size_t index = hashFunction(key);
        const SinglyLinkedList<HashNode>& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if ((*it).key == key) {
                return true;
            }
        }
        return false;
    }

    const V& get(const K& key) const {
        if (capacity == 0) throw std::out_of_range("Key not found in HashTable");
        size_t index = hashFunction(key);
        const SinglyLinkedList<HashNode>& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if ((*it).key == key) {
                return (*it).value;
            }
        }
        throw std::out_of_range("Key not found in HashTable");
    }
    
    V& get(const K& key) {
        if (capacity == 0) throw std::out_of_range("Key not found in HashTable");
        size_t index = hashFunction(key);
        SinglyLinkedList<HashNode>& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if ((*it).key == key) {
                return (*it).value;
            }
        }
        throw std::out_of_range("Key not found in HashTable");
    }

    void clear() noexcept {
        table.clear();
        size = 0;
        capacity = 0;
    }

    // Swap utility
    void swap(HashTable& other) noexcept {
        std::swap(table, other.table);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }
    
    size_t getSize() const noexcept { return size; }
    bool isEmpty() const noexcept { return size == 0; }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_HASHTABLE_HPP
