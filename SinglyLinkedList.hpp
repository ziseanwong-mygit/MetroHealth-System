#ifndef SINGLY_LINKED_LIST_HPP
#define SINGLY_LINKED_LIST_HPP

#include "Patient.hpp"
#include <iostream>

struct Node {
    Patient data;
    Node* next;
    
    Node(const Patient& p) : data(p), next(nullptr) {}
};

class SinglyLinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    // Copy constructor (deep copy)
    SinglyLinkedList(const SinglyLinkedList& other) : head(nullptr), tail(nullptr), size(0) {
        Node* curr = other.head;
        while (curr != nullptr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    // Copy assignment operator (deep copy)
    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            clear();
            Node* curr = other.head;
            while (curr != nullptr) {
                pushBack(curr->data);
                curr = curr->next;
            }
        }
        return *this;
    }

    ~SinglyLinkedList() {
        clear();
    }

    // Copy Constructor (Deep Copy)
    SinglyLinkedList(const SinglyLinkedList& other) : head(nullptr), tail(nullptr), size(0) {
        Node* curr = other.head;
        while (curr != nullptr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }
    // Copy Assignment Operator (Deep Copy)
    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            clear();
            Node* curr = other.head;
            while (curr != nullptr) {
                pushBack(curr->data);
                curr = curr->next;
            }
        }
        return *this;
    }

    void clear() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = tail = nullptr;
        size = 0;
    }

    void pushBack(const Patient& p) {
        Node* newNode = new Node(p);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    int getSize() const { return size; }
    Node* getHead() const { return head; }

    // Updates the head pointer after an in-place sort that rewires node links (e.g. Merge Sort).
    // Also recomputes the tail pointer by walking to the end of the new order.
    void setHead(Node* newHead) {
        head = newHead;
        // Recompute tail so pushBack() stays correct after sorting
        tail = head;
        if (tail != nullptr) {
            while (tail->next != nullptr) {
                tail = tail->next;
            }
        }
    }
};

#endif