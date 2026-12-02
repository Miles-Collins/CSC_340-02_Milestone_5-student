/**
 * @file doubly_linked_list.cpp
 * @author Miles Collins
 * @brief Implementation file for the DoublyLinkedList class managing FIFO/LRU node ordering.
 *
 * @details Change Log:
 *   - 09/2026: Created initial DoublyLinkedList implementation for Milestone 1.
 *   - 11/2026: Integrated with Milestone 5 CacheManager for eviction and promotion tracking.
 *   - 12/02/2026: Added Doxygen documentation and pseudocode blocks for all methods; matched printList leading blank line.
 */

#include "doubly_linked_list.h"
#include "milestone5.h"

/**
 * @brief Constructs an empty Doubly Linked List.
 * Initializes head and tail pointers to nullptr and size to 0.
 */
DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

/**
 * @brief Destroys the Doubly Linked List object.
 * Deallocates all nodes by calling clear().
 */
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

/**
 * @brief Returns the number of nodes currently in the list.
 * @return Current node count.
 *
 * Pseudocode:
 * FUNCTION getSize():
 *     RETURN size
 * END FUNCTION
 */
int DoublyLinkedList::getSize() {
    return size;
}

/**
 * @brief Checks whether the list contains zero nodes.
 * @return True if size is 0; false otherwise.
 *
 * Pseudocode:
 * FUNCTION isEmpty():
 *     RETURN size == 0
 * END FUNCTION
 */
bool DoublyLinkedList::isEmpty() {
    return size == 0;
}

/**
 * @brief Inserts a node at the front (head) of the doubly linked list.
 * @param key The integer key to assign to the node.
 * @param newNode Pointer to the DllNode to insert.
 *
 * Pseudocode:
 * FUNCTION insertAtHead(key, newNode):
 *     IF newNode is nullptr THEN RETURN
 *     newNode.key = key, newNode.prev = nullptr, newNode.next = head
 *     IF isEmpty() THEN
 *         head = newNode, tail = newNode
 *     ELSE
 *         head.prev = newNode, head = newNode
 *     END IF
 *     size = size + 1
 * END FUNCTION
 */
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

/**
 * @brief Inserts a node at the back (tail) of the doubly linked list.
 * @param key The integer key to assign to the node.
 * @param newNode Pointer to the DllNode to insert.
 *
 * Pseudocode:
 * FUNCTION insertAtTail(key, newNode):
 *     IF newNode is nullptr THEN RETURN
 *     newNode.key = key, newNode.prev = tail, newNode.next = nullptr
 *     IF isEmpty() THEN
 *         head = newNode, tail = newNode
 *     ELSE
 *         tail.next = newNode, tail = newNode
 *     END IF
 *     size = size + 1
 * END FUNCTION
 */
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

/**
 * @brief Removes and deallocates the node at the head of the list.
 *
 * Pseudocode:
 * FUNCTION removeHeaderNode():
 *     IF isEmpty() THEN RETURN
 *     temp = head
 *     IF head == tail THEN
 *         head = nullptr, tail = nullptr
 *     ELSE
 *         head = head.next, head.prev = nullptr
 *     END IF
 *     FREE temp
 *     size = size - 1
 * END FUNCTION
 */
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

/**
 * @brief Removes and deallocates the node at the tail of the list.
 *
 * Pseudocode:
 * FUNCTION removeTailNode():
 *     IF isEmpty() THEN RETURN
 *     temp = tail
 *     IF tail == head THEN
 *         head = nullptr, tail = nullptr
 *     ELSE
 *         tail = tail.prev, tail.next = nullptr
 *     END IF
 *     FREE temp
 *     size = size - 1
 * END FUNCTION
 */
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

/**
 * @brief Searches for and removes the node matching the given key from the list.
 * @param key The integer key of the node to remove.
 *
 * Pseudocode:
 * FUNCTION remove(key):
 *     curr = head
 *     WHILE curr is not nullptr AND curr.key != key DO
 *         curr = curr.next
 *     END WHILE
 *     IF curr is nullptr THEN RETURN
 *     IF curr == head THEN removeHeaderNode()
 *     ELSE IF curr == tail THEN removeTailNode()
 *     ELSE
 *         UNLINK curr from neighbors
 *         FREE curr
 *         size = size - 1
 *     END IF
 * END FUNCTION
 */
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

/**
 * @brief Locates the node matching the given key and moves it to the head of the list.
 * @param key The integer key of the node to promote.
 *
 * Pseudocode:
 * FUNCTION moveNodeToHead(key):
 *     IF isEmpty() OR head == tail THEN RETURN
 *     LOCATE curr with curr.key == key
 *     IF curr is nullptr OR curr == head THEN RETURN
 *     UNLINK curr from current position
 *     INSERT curr before head and set head = curr
 * END FUNCTION
 */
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

/**
 * @brief Locates the node matching the given key and moves it to the tail of the list.
 * @param key The integer key of the node to demote.
 *
 * Pseudocode:
 * FUNCTION moveNodeToTail(key):
 *     IF isEmpty() OR tail == head THEN RETURN
 *     LOCATE curr with curr.key == key
 *     IF curr is nullptr OR curr == tail THEN RETURN
 *     UNLINK curr from current position
 *     ATTACH curr after tail and set tail = curr
 * END FUNCTION
 */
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

/**
 * @brief Removes and deletes all nodes in the list until it is empty.
 *
 * Pseudocode:
 * FUNCTION clear():
 *     WHILE NOT isEmpty() DO
 *         removeHeaderNode()
 *     END WHILE
 * END FUNCTION
 */
void DoublyLinkedList::clear() {
    while (!isEmpty()) {
        removeHeaderNode();
    }
}

/**
 * @brief Prints all node payloads from head to tail to file and console.
 *
 * Pseudocode:
 * FUNCTION printList():
 *     LOG ""
 *     LOG "Here are the FIFO List contents: "
 *     curr = head
 *     WHILE curr is not nullptr DO
 *         LOG formatted node fields (key, fullName, address, city, state, zip)
 *         curr = curr.next
 *     END WHILE
 *     LOG "End of FIFO List"
 * END FUNCTION
 */
void DoublyLinkedList::printList() {
    logToFileAndConsole("");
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

/**
 * @brief Prints all node payloads in reverse order from tail to head to file and console.
 *
 * Pseudocode:
 * FUNCTION reversePrintList():
 *     LOG "Here are the FIFO List contents (reverse): "
 *     curr = tail
 *     WHILE curr is not nullptr DO
 *         LOG formatted node fields (key, fullName, address, city, state, zip)
 *         curr = curr.prev
 *     END WHILE
 *     LOG "End of FIFO List"
 * END FUNCTION
 */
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