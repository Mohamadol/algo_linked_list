#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>
#include <stdexcept>

template <typename T>
class LinkedList
{
private:
    struct Node
    {
        T data;
        Node *next;
        Node(const T &value);
    };

    Node *traverse(size_t index);

    Node *head;
    Node *tail;
    size_t size_;

public:
    LinkedList();
    ~LinkedList();

    void append(const T &value);            // Add to end
    void prepend(const T &value);           // Add to beginning
    void add(const T &value, size_t index); // Insert at index
    void remove(size_t index);              // Remove at index
    bool contains(const T &value) const;
    size_t size() const;
    void print() const;
    void clear();
};

// include template implementation file
#include "linked_list.tpp"

#endif // LINKED_LIST_H
