#pragma once
#include "linked_list.h"

// Node constructor
template <typename T>
LinkedList<T>::Node::Node(const T &value)
    : data(value), next(nullptr) {}

// LinkedList constructor
template <typename T>
LinkedList<T>::LinkedList()
    : head(nullptr), tail(nullptr), size_(0) {}

// Destructor
template <typename T>
LinkedList<T>::~LinkedList()
{
    clear();
}

// Append to the end
template <typename T>
void LinkedList<T>::append(const T &value)
{
    Node *new_node = new Node(value);
    if (size_ == 0)
    {
        this->head = new_node;
        this->tail = new_node;
    }
    else
    {
        this->tail->next = new_node;
        this->tail = new_node;
    }
    size_++;
}

// Prepend to the beginning
template <typename T>
void LinkedList<T>::prepend(const T &value)
{
    auto new_node = new Node(value);
    if (size_ == 0)
    {
        tail = head = new_node;
    }
    else
    {
        new_node->next = head;
        head = new_node;
    }

    size_++;
}

template <typename T>
typename LinkedList<T>::Node *LinkedList<T>::traverse(size_t index)
{
    if (index >= size_)
    {
        throw std::out_of_range("index is too big!");
    }

    if (index == 0)
    {
        return head;
    }

    if (index == size_ - 1)
    {
        return tail;
    }

    Node *current_node = head;
    for (size_t i = 0; i < index; ++i)
    {
        current_node = current_node->next;
    }

    return current_node;
}

// Insert at index
template <typename T>
void LinkedList<T>::add(const T &value, size_t index)
{
    if (index > size_)
    {
        throw std::out_of_range("index is too big!");
    }
    else if (index == 0)
    {
        prepend(value);
    }
    else if (index == size_)
    {
        append(value);
    }
    else
    {
        Node *node_before = traverse(index - 1);
        // insert the new node
        auto new_node = new Node(value);
        auto tmp_ptr = node_before->next;
        node_before->next = new_node;
        new_node->next = tmp_ptr;
        size_++;
    }
}

// Remove at index
template <typename T>
void LinkedList<T>::remove(size_t index)
{
    if (index >= size_)
    {
        throw std::out_of_range("remove(): index out of range");
    }

    if (index == 0)
    {
        Node *victim = head;
        head = head->next;
        delete victim;
        // if list had only one node, update tail too
        if (!head)
            tail = nullptr;
    }
    else
    {
        Node *prev = traverse(index - 1);
        Node *victim = prev->next;
        if (index == size_ - 1)
        {
            // removing tail
            prev->next = nullptr;
            delete tail;
            tail = prev;
        }
        else
        {
            // removing from the middle
            prev->next = victim->next;
            delete victim;
        }
    }

    --size_;
}

// Check if contains value
template <typename T>
bool LinkedList<T>::contains(const T &value) const
{
    bool found = false;
    Node *current_node = head;
    while (current_node)
    {
        if (current_node->data == value)
        {
            found = true;
            break;
        }
        current_node = current_node->next;
    }
    return found;
}

// Get size
template <typename T>
size_t LinkedList<T>::size() const
{
    return size_;
}

// Print all elements
template <typename T>
void LinkedList<T>::print() const
{
    if (size_ == 0)
    {
        std::cout << "List is empty..." << std::endl;
        return;
    }

    Node *current_node = head;
    size_t index = 0;

    while (current_node)
    {
        std::cout << "Node " << index + 1 << " -- " << current_node->data << std::endl;
        current_node = current_node->next;
        index++;
    }
}

// Clear the list
template <typename T>
void LinkedList<T>::clear()
{
    while (head)
    {
        Node *next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    size_ = 0;
}
