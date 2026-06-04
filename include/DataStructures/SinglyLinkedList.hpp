#ifndef CUSTOM_STL_SINGLYLINKEDLIST_HPP
#define CUSTOM_STL_SINGLYLINKEDLIST_HPP

#include <stdexcept>
#include <cstddef>
#include <iterator>

namespace CustomSTL {

template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size;

public:
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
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
        Iterator& operator++() { current = current->next; return *this; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
        bool operator==(const Iterator& other) const { return current == other.current; }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
    
    class ConstIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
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
        ConstIterator& operator++() { current = current->next; return *this; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
        bool operator==(const ConstIterator& other) const { return current == other.current; }
    };

    ConstIterator begin() const { return ConstIterator(head); }
    ConstIterator end() const { return ConstIterator(nullptr); }

    SinglyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~SinglyLinkedList() {
        clear();
    }

    // Deep-copy constructor
    SinglyLinkedList(const SinglyLinkedList& other) : head(nullptr), tail(nullptr), size(0) {
        const Node* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    // Copy assignment via copy-and-swap
    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            SinglyLinkedList tmp(other);
            swap(tmp);
        }
        return *this;
    }

    SinglyLinkedList(SinglyLinkedList&& other) noexcept : head(other.head), tail(other.tail), size(other.size) {
        other.head = nullptr;
        other.tail = nullptr;
        other.size = 0;
    }

    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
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

    void swap(SinglyLinkedList& other) noexcept {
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
            tail = newNode;
        }
        size++;
    }

    void pop_front() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
        
        if (size == 0) {
            tail = nullptr;
        }
    }
    
    const T& front() const {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return head->data;
    }
    
    T& front() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return head->data;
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

#endif // CUSTOM_STL_SINGLYLINKEDLIST_HPP
