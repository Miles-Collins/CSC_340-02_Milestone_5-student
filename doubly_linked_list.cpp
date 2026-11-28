#include "doubly_linked_list.h"

#include "milestone5.h"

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

void DoublyLinkedList::removeHeaderNode() {
    if (isEmpty()) {
        return;
    }
    DllNode* temp = head;
    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    } else {
        head = head->next;
        head->prev = nullptr;
    }
    delete temp;
    temp = nullptr;
    size--;
}

void DoublyLinkedList::removeTailNode() {
    if (isEmpty()) {
        return;
    }
    DllNode* temp = tail;
    if (tail == head) {
        head = nullptr;
        tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
    }
    delete temp;
    temp = nullptr;
    size--;
}

void DoublyLinkedList::remove(int key) {
    DllNode* curr = head;
    while (curr != nullptr && curr->key != key)  {
        curr = curr->next;
    }
    if (curr == nullptr) {
        return; // Key not found
    }
    // Found the correct Node, now remove by changing the Nodes around it
    if (curr == head) {
        removeHeaderNode();
    } else if (curr == tail) {
        removeTailNode();
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
        delete curr;
        curr = nullptr;
        size--;
    }
}

void DoublyLinkedList::moveNodeToHead(int key) {
    if (isEmpty() || head == tail) {
        return;
    }
    DllNode* curr = head;
    while (curr != nullptr && curr->key != key) {
        curr = curr->next;
    }
    if (curr == nullptr || curr == head) {
        return; // Node not found, or Node is already the head;
    }
    // Found the node, unlink from current position
    if (curr == tail) {
        tail = curr->prev;
        tail->next = nullptr;
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }
    // Now that the Node is removed from current position, move to head;
    curr->prev = nullptr;
    curr->next = head;
    head->prev = curr;
    head = curr;
}

void DoublyLinkedList::moveNodeToTail(int key) {
    if (isEmpty() || tail == head) {
        return;
    }
    DllNode* curr = tail;
    while (curr != nullptr && curr-> key != key) {
        curr = curr->next;
    }
    if (curr == nullptr || curr == tail) {
        return;
    }
    // Now move around parts;
    if (curr == head) {
        head = curr->next;
        head->prev = nullptr;
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }
    tail->next = curr;
    curr->prev = tail;
    curr->next = nullptr;
    tail = curr;
}

void DoublyLinkedList::clear() {
    while (!isEmpty()) {
        removeHeaderNode();
    }
}

void DoublyLinkedList::printList() {
    logToFileAndConsole("Here are the FIFO List contents: ");
    DllNode* curr = head;
    while (curr != nullptr) {
        std::string line = "FIFO Node contents-> Key: " + std::to_string(curr->key) +
                           ", fullName: " + curr->fullName +
                           ", address: " + curr->address +
                           ", city: " + curr->city +
                           ", state: " + curr->state +
                           ", zip: " + curr->zip + " ";
        logToFileAndConsole(line);
        curr = curr->next;
    }
    logToFileAndConsole("End of FIFO List");
}

void DoublyLinkedList::reversePrintList() {
    logToFileAndConsole("Here are the FIFO List contents (reverse): ");
    DllNode* curr = tail;
    while (curr != nullptr) {
        std::string line = "FIFO Node contents-> Key: " + std::to_string(curr->key) +
                           ", fullName: " + curr->fullName +
                           ", address: " + curr->address +
                           ", city: " + curr->city +
                           ", state: " + curr->state +
                           ", zip: " + curr->zip + " ";
        logToFileAndConsole(line);
        curr = curr->prev;
    }
    logToFileAndConsole("End of FIFO List");
}