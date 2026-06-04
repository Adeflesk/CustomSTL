#ifndef CUSTOM_STL_DOUBLYLINKEDLIST_HPP
#define CUSTOM_STL_DOUBLYLINKEDLIST_HPP

#include <stdexcept>
#include <cstddef>
#include <utility>
#include <iterator>

namespace CustomSTL {

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        explicit Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size;

public:
    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
    private:
        Node* current;
    public:
        explicit Iterator(Node* node) : current(node) {}
        reference operator*() const { return current->data; }
        pointer operator->() const { return &(current->data); }
        
        Iterator& operator++() {
            if (current) current = current->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        Iterator& operator--() {
            if (current) current = current->prev;
            return *this;
        }
        Iterator operator--(int) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }
        
        bool operator!=(const Iterator& other) const { return current != other.current; }
        bool operator==(const Iterator& other) const { return current == other.current; }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    class ConstIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;
    private:
        const Node* current;
    public:
        explicit ConstIterator(const Node* node) : current(node) {}
        reference operator*() const { return current->data; }
        pointer operator->() const { return &(current->data); }
        
        ConstIterator& operator++() {
            if (current) current = current->next;
            return *this;
        }
        ConstIterator operator++(int) {
            ConstIterator tmp = *this;
            ++(*this);
            return tmp;
        }
        ConstIterator& operator--() {
            if (current) current = current->prev;
            return *this;
        }
        ConstIterator operator--(int) {
            ConstIterator tmp = *this;
            --(*this);
            return tmp;
        }
        
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
        bool operator==(const ConstIterator& other) const { return current == other.current; }
    };

    ConstIterator begin() const { return ConstIterator(head); }
    ConstIterator end() const { return ConstIterator(nullptr); }
    ConstIterator cbegin() const { return ConstIterator(head); }
    ConstIterator cend() const { return ConstIterator(nullptr); }

    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    // Deep-copy constructor
    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr), size(0) {
        const Node* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    // Copy assignment via copy-and-swap
    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            DoublyLinkedList tmp(other);
            swap(tmp);
        }
        return *this;
    }

    // Move constructor
    DoublyLinkedList(DoublyLinkedList&& other) noexcept : head(other.head), tail(other.tail), size(other.size) {
        other.head = nullptr;
        other.tail = nullptr;
        other.size = 0;
    }

    // Move assignment
    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            size = other.size;
            other.head = nullptr;
            other.tail = nullptr;
            other.size = 0;
        }
        return *this;
    }

    void swap(DoublyLinkedList& other) noexcept {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
        std::swap(size, other.size);
    }

    void push_front(const T& value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    void pop_front() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        Node* temp = head;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete temp;
        size--;
    }

    void pop_back() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        Node* temp = tail;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete temp;
        size--;
    }
    
    const T& front() const {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return head->data;
    }
    
    T& front() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return head->data;
    }

    const T& back() const {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return tail->data;
    }

    T& back() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return tail->data;
    }

    void clear() {
        while (!isEmpty()) {
            pop_front();
        }
    }

    size_t getSize() const noexcept { return size; }
    bool isEmpty() const noexcept { return size == 0; }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_DOUBLYLINKEDLIST_HPP
