/**
 * @file cache_manager.cpp
 * @author Miles Collins
 * @brief Implementation file for the CacheManager class coordinating a HashTable, DoublyLinkedList (FIFO/LRU), and BinarySearchTree.
 *
 * @details Change Log:
 *   - 11/2026: Implemented CacheManager synchronization across HashTable, DoublyLinkedList, and BinarySearchTree for Milestone 5.
 *   - 12/02/2026: Added Doxygen documentation and pseudocode blocks for all methods.
 */

#include "cache_manager.h"
#include "milestone5.h"
#include <iostream>

/**
 * @brief Returns a pointer to the internal HashTable.
 * @return Pointer to the HashTable instance.
 *
 * Pseudocode:
 * FUNCTION getTable():
 *     RETURN hashTable
 * END FUNCTION
 */
HashTable* CacheManager::getTable() {
    return hashTable;
}

/**
 * @brief Returns a pointer to the internal DoublyLinkedList.
 * @return Pointer to the DoublyLinkedList instance.
 *
 * Pseudocode:
 * FUNCTION getList():
 *     RETURN doublyLinkedList
 * END FUNCTION
 */
DoublyLinkedList* CacheManager::getList() {
    return doublyLinkedList;
}

/**
 * @brief Returns a pointer to the internal BinarySearchTree.
 * @return Pointer to the BinarySearchTree instance.
 *
 * Pseudocode:
 * FUNCTION getBst():
 *     RETURN binarySearchTree
 * END FUNCTION
 */
BinarySearchTree* CacheManager::getBst() {
    return binarySearchTree;
}

/**
 * @brief Returns the current number of items stored in the cache.
 * @return Current cache size.
 *
 * Pseudocode:
 * FUNCTION getSize():
 *     RETURN doublyLinkedList.getSize()
 * END FUNCTION
 */
int CacheManager::getSize() {
    return doublyLinkedList->getSize();
}

/**
 * @brief Checks whether the cache is currently empty.
 * @return True if cache contains zero items; false otherwise.
 *
 * Pseudocode:
 * FUNCTION isEmpty():
 *     RETURN doublyLinkedList.isEmpty()
 * END FUNCTION
 */
bool CacheManager::isEmpty() {
    return doublyLinkedList->isEmpty();
}

/**
 * @brief Returns the maximum capacity configured for the cache.
 * @return Maximum cache size.
 *
 * Pseudocode:
 * FUNCTION getMaxCacheSize():
 *     RETURN maxCacheSize
 * END FUNCTION
 */
int CacheManager::getMaxCacheSize() {
    return maxCacheSize;
}

/**
 * @brief Inserts or updates an entry across the DoublyLinkedList, HashTable, and BinarySearchTree, evicting the oldest item if full.
 * @param curKey The integer key for the cache entry.
 * @param myNode Pointer to the DllNode containing the entry payload.
 * @return True if added or updated successfully; false if myNode is nullptr or maxCacheSize <= 0.
 *
 * Pseudocode:
 * FUNCTION add(curKey, myNode):
 *     IF myNode is nullptr OR maxCacheSize <= 0 THEN RETURN false
 *     IF contains(curKey) THEN
 *         UPDATE existing DllNode payload fields from myNode
 *         doublyLinkedList.moveNodeToHead(curKey)
 *         FREE myNode
 *         RETURN true
 *     END IF
 *     IF doublyLinkedList.getSize() >= maxCacheSize THEN
 *         oldestKey = doublyLinkedList.tail.key
 *         REMOVE oldestKey from hashTable, binarySearchTree, and doublyLinkedList
 *     END IF
 *     INSERT myNode into doublyLinkedList (head), hashTable, and binarySearchTree
 *     RETURN true
 * END FUNCTION
 */
bool CacheManager::add(int curKey, DllNode* myNode) {
    if (myNode == nullptr || maxCacheSize <= 0) {
        return false; // Invalid node pointer, or cache capacity is 0;
    }

    // Key already exists in cache, update its payload and promote to head of FIFO list;
    if (contains(curKey)) {
        HashNode* existingHashNode = hashTable->getItem(curKey);
        if (existingHashNode != nullptr && existingHashNode->fifoNode != nullptr) {
            existingHashNode->fifoNode->fullName = myNode->fullName;
            existingHashNode->fifoNode->address = myNode->address;
            existingHashNode->fifoNode->city = myNode->city;
            existingHashNode->fifoNode->state = myNode->state;
            existingHashNode->fifoNode->zip = myNode->zip;
            doublyLinkedList->moveNodeToHead(curKey);
        }
        // Free the unused incoming node since the existing DllNode pointer was reused;
        delete myNode;
        return true;
    }

    // Cache is at full capacity, evict the oldest entry (tail of FIFO list) from all structures;
    if (doublyLinkedList->getSize() >= maxCacheSize) {
        if (doublyLinkedList->tail != nullptr) {
            int oldestKey = doublyLinkedList->tail->key;
            hashTable->remove(oldestKey);
            binarySearchTree->removeNode(oldestKey);
            doublyLinkedList->removeTailNode();
        }
    }

    // Insert the new node at the head of the FIFO list and link it in both HashTable and BST;
    doublyLinkedList->insertAtHead(curKey, myNode);
    HashNode* newHashNode = new HashNode(curKey, myNode);
    hashTable->add(curKey, newHashNode);
    binarySearchTree->addToTree(curKey, myNode);

    return true;
}

/**
 * @brief Removes an entry with the given key from all three underlying data structures.
 * @param curKey The integer key to remove.
 * @return True if the key existed and was removed; false otherwise.
 *
 * Pseudocode:
 * FUNCTION remove(curKey):
 *     IF NOT contains(curKey) THEN RETURN false
 *     hashTable.remove(curKey)
 *     binarySearchTree.removeNode(curKey)
 *     doublyLinkedList.remove(curKey)
 *     RETURN true
 * END FUNCTION
 */
bool CacheManager::remove(int curKey) {
    if (!contains(curKey)) {
        return false; // Key does not exist in cache;
    }

    // Remove from HashTable and BST first so no dangling DllNode* pointers remain;
    hashTable->remove(curKey);
    binarySearchTree->removeNode(curKey);
    doublyLinkedList->remove(curKey);

    return true;
}

/**
 * @brief Clears all entries from the HashTable, BinarySearchTree, and DoublyLinkedList.
 *
 * Pseudocode:
 * FUNCTION clear():
 *     hashTable.clear()
 *     binarySearchTree.clear()
 *     doublyLinkedList.clear()
 * END FUNCTION
 */
void CacheManager::clear() {
    // Clear HashTable and BST before DoublyLinkedList so no dangling DllNode* pointers remain;
    hashTable->clear();
    binarySearchTree->clear();
    doublyLinkedList->clear();
}

/**
 * @brief Retrieves the DllNode associated with curKey and promotes it to the head of the FIFO list.
 * @param curKey The integer key to look up.
 * @return Pointer to the matching DllNode, or nullptr if not found.
 *
 * Pseudocode:
 * FUNCTION getItem(curKey):
 *     hashNode = hashTable.getItem(curKey)
 *     IF hashNode is nullptr THEN RETURN nullptr
 *     doublyLinkedList.moveNodeToHead(curKey)
 *     RETURN hashNode.fifoNode
 * END FUNCTION
 */
DllNode* CacheManager::getItem(int curKey) {
    HashNode* hashNode = hashTable->getItem(curKey);
    if (hashNode == nullptr) {
        return nullptr; // Key not found in cache;
    }

    // Promote accessed node to head of FIFO list and return its DllNode pointer;
    doublyLinkedList->moveNodeToHead(curKey);
    return hashNode->fifoNode;
}

/**
 * @brief Checks whether the cache contains an entry with the given key.
 * @param curKey The integer key to check.
 * @return True if present in the cache; false otherwise.
 *
 * Pseudocode:
 * FUNCTION contains(curKey):
 *     RETURN hashTable.contains(curKey)
 * END FUNCTION
 */
bool CacheManager::contains(int curKey) {
    return hashTable->contains(curKey);
}

/**
 * @brief Prints the full contents of the cache across the FIFO list, hash table, and BST traversals.
 *
 * Pseudocode:
 * FUNCTION printCache():
 *     LOG "Printing out the cache contents"
 *     doublyLinkedList.printList()
 *     hashTable.printTable()
 *     binarySearchTree.printInOrder()
 *     binarySearchTree.printReverseOrder()
 *     LOG "End of cache contents"
 * END FUNCTION
 */
void CacheManager::printCache() {
    logToFileAndConsole("");
    logToFileAndConsole("");
    logToFileAndConsole("Printing out the cache contents");
    logToFileAndConsole("");

    // Print FIFO doubly linked list followed by hash table buckets;
    doublyLinkedList->printList();
    logToFileAndConsole("");
    hashTable->printTable();

    // Print BST in both ascending (in-order) and descending (reverse-order);
    binarySearchTree->printInOrder();
    binarySearchTree->printReverseOrder();

    logToFileAndConsole("");
    logToFileAndConsole("End of cache contents");
    logToFileAndConsole("");
}

/**
 * @brief Prints all cache keys within the inclusive range [low, high] via the BinarySearchTree.
 * @param low Lower bound of the key range.
 * @param high Upper bound of the key range.
 *
 * Pseudocode:
 * FUNCTION printRange(low, high):
 *     LOG empty line
 *     binarySearchTree.printRange(low, high)
 * END FUNCTION
 */
void CacheManager::printRange(int low, int high) {
    logToFileAndConsole("");
    binarySearchTree->printRange(low, high);
}

/**
 * @brief Prints all cache keys sorted in either ascending or descending order.
 * @param ascending True for ascending (in-order) traversal; false for descending (reverse-order) traversal.
 *
 * Pseudocode:
 * FUNCTION printSort(ascending):
 *     IF ascending THEN binarySearchTree.printInOrder()
 *     ELSE binarySearchTree.printReverseOrder()
 * END FUNCTION
 */
void CacheManager::printSort(bool ascending) {
    // Delegate ascending sort to in-order traversal and descending to reverse-order;
    if (ascending) {
        binarySearchTree->printInOrder();
    } else {
        binarySearchTree->printReverseOrder();
    }
}