#include "doubly_linked_list.h"

DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

int DoublyLinkedList::getSize() {
    return size;
}

bool DoublyLinkedList::isEmpty() {
    return size == 0;
}

void DoublyLinkedList::insertAtHead(int key, DllNode *newNode) {
    if (newNode == nullptr) {
        return;
    }
    newNode->key = key;
    newNode->prev = nullptr;
    newNode->next = head;

    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    } else {
        head->prev = newNode;
        head = newNode;
    }
    size++;
}

void DoublyLinkedList::insertAtTail(int key, DllNode *newNode) {
    if (newNode == nullptr) {
        return;
    }
    newNode->key = key;
    newNode->prev = tail;
    newNode->next = nullptr;
    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    size++;
}
