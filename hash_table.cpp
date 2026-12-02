/**
 * @file hash_table.cpp
 * @author Miles Collins
 * @brief Implementation file for the separate-chaining HashTable class.
 *
 * @details Change Log:
 *   - 11/2026: Updated hash table methods for Milestone 5 Cache Manager integration.
 *   - 12/02/2026: Added Doxygen documentation and pseudocode blocks for all methods.
 */

#include "hash_table.h"
#include "milestone5.h"
#include <iostream>

/**
 * @brief Returns the underlying array of bucket head pointers.
 * @return Pointer to the array of HashNode* pointers.
 *
 * Pseudocode:
 * FUNCTION getTable():
 *     RETURN table
 * END FUNCTION
 */
HashNode** HashTable::getTable() {
    return table;
}

/**
 * @brief Computes a non-negative bucket index for a given integer key.
 * @param key The integer key to hash.
 * @return Bucket index in the range [0, numberOfBuckets - 1], or 0 if numberOfBuckets <= 0.
 *
 * Pseudocode:
 * FUNCTION calculateHashCode(key):
 *     IF numberOfBuckets <= 0 THEN RETURN 0
 *     mod = key MOD numberOfBuckets
 *     RETURN (mod < 0) ? (mod + numberOfBuckets) : mod
 * END FUNCTION
 */
int HashTable::calculateHashCode(int key) {
    if (numberOfBuckets <= 0) {
        return 0;
    }
    int mod = key % numberOfBuckets;
    return (mod < 0) ? (mod + numberOfBuckets) : (mod);
}

/**
 * @brief Checks whether the hash table contains zero entries.
 * @return True if numberOfItems is 0; false otherwise.
 *
 * Pseudocode:
 * FUNCTION isEmpty():
 *     RETURN numberOfItems == 0
 * END FUNCTION
 */
bool HashTable::isEmpty() {
    return numberOfItems == 0;
}

/**
 * @brief Returns the total number of items currently stored across all buckets.
 * @return Count of stored items.
 *
 * Pseudocode:
 * FUNCTION getNumberOfItems():
 *     RETURN numberOfItems
 * END FUNCTION
 */
int HashTable::getNumberOfItems() {
    return numberOfItems;
}

/**
 * @brief Inserts a new HashNode at the head of its target bucket chain if the key does not already exist.
 * @param key The integer key associated with the node.
 * @param newNode Pointer to the HashNode to insert.
 * @return True if inserted successfully; false if newNode is nullptr or key already exists.
 *
 * Pseudocode:
 * FUNCTION add(key, newNode):
 *     IF newNode is nullptr THEN RETURN false
 *     index = calculateHashCode(key)
 *     curr = table[index]
 *     WHILE curr is not nullptr DO
 *         IF curr.key == key THEN RETURN false
 *         curr = curr.next
 *     END WHILE
 *     newNode.key = key
 *     newNode.prev = nullptr
 *     newNode.next = table[index]
 *     IF table[index] is not nullptr THEN table[index].prev = newNode
 *     table[index] = newNode
 *     numberOfItems = numberOfItems + 1
 *     RETURN true
 * END FUNCTION
 */
bool HashTable::add(int key, HashNode* newNode) {
    if (newNode == nullptr) {
        return false;
    }
    // Find bucket to put in
    int index = calculateHashCode(key);

    // Prevent duplicate keys in the same bucket
    HashNode* curr = table[index];
    while (curr != nullptr) {
        if (curr->key == key) {
            // return false because this is a duplicate key in bucket
            return false;
        }
        curr = curr->next;
    }

    // Assign values to the newNode before insertion
    newNode->key = key;
    newNode->prev = nullptr;
    newNode->next = table[index];
    // Checks if bucket is empty, if it isn't set head-> prev to newNode
    if (table[index] != nullptr) {
        table[index]->prev = newNode;
    }
    // Set newNode to head of the bucket
    table[index] = newNode;

    // Lastly, update the number of items in bucket
    numberOfItems++;
    return true;
}

/**
 * @brief Removes and deletes the HashNode matching the given key from its bucket chain.
 * @param key The integer key to remove.
 * @return True if the key was found and removed; false otherwise.
 *
 * Pseudocode:
 * FUNCTION remove(key):
 *     index = calculateHashCode(key)
 *     curr = table[index]
 *     WHILE curr is not nullptr AND curr.key != key DO
 *         curr = curr.next
 *     END WHILE
 *     IF curr is nullptr THEN RETURN false
 *     UNLINK curr from doubly linked bucket chain
 *     FREE curr
 *     numberOfItems = numberOfItems - 1
 *     RETURN true
 * END FUNCTION
 */
bool HashTable::remove(int key) {
    int index = calculateHashCode(key);
    HashNode* curr = table[index];

    while (curr != nullptr && curr-> key != key) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    // Check to see if the node to be removed is the head
    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    } else {
        //  It is the head, so set the head to curr->next
        table[index] = curr->next;
    }

    // Check to see if it the tail
    if (curr->next != nullptr) {
        // Not tail
        curr->next->prev = curr->prev;
    }

    delete curr;
    curr = nullptr;
    numberOfItems--;
    return true;
}

/**
 * @brief Searches for and returns the HashNode matching the given key.
 * @param key The integer key to look up.
 * @return Pointer to the matching HashNode, or nullptr if not found.
 *
 * Pseudocode:
 * FUNCTION getItem(key):
 *     index = calculateHashCode(key)
 *     curr = table[index]
 *     WHILE curr is not nullptr DO
 *         IF curr.key == key THEN RETURN curr
 *         curr = curr.next
 *     END WHILE
 *     RETURN nullptr
 * END FUNCTION
 */
HashNode* HashTable::getItem(int key) {
    int index = calculateHashCode(key);
    HashNode* curr = table[index];

    while (curr != nullptr) {
        if (curr->key == key) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

/**
 * @brief Checks whether a key exists in the hash table.
 * @param key The integer key to check.
 * @return True if the key exists; false otherwise.
 *
 * Pseudocode:
 * FUNCTION contains(key):
 *     RETURN getItem(key) is not nullptr
 * END FUNCTION
 */
bool HashTable::contains(int key) {
    return getItem(key);
}

/**
 * @brief Deletes all HashNodes across all buckets and resets numberOfItems to 0.
 *
 * Pseudocode:
 * FUNCTION clear():
 *     IF table is nullptr THEN RETURN
 *     FOR i FROM 0 TO numberOfBuckets - 1 DO
 *         curr = table[i]
 *         WHILE curr is not nullptr DO
 *             next = curr.next
 *             FREE curr
 *             curr = next
 *         END WHILE
 *         table[i] = nullptr
 *     END FOR
 *     numberOfItems = 0
 * END FUNCTION
 */
void HashTable::clear() {
    if (table == nullptr) {
        return;
    }
    for (int i = 0; i < numberOfBuckets; ++i) {
        HashNode* curr = table[i];
        while (curr != nullptr) {
            HashNode* next = curr->next;
            delete curr;
            curr = next;
        }
        table[i] = nullptr;
    }
    numberOfItems = 0;
}

/**
 * @brief Logs the contents of every bucket in the hash table to file and console.
 *
 * Pseudocode:
 * FUNCTION printTable():
 *     LOG header with numberOfItems
 *     FOR i FROM 0 TO numberOfBuckets - 1 DO
 *         IF table[i] is nullptr THEN
 *             LOG "Bucket " + i + ": Empty"
 *         ELSE
 *             LOG "Bucket " + i + ": "
 *             FOR each node curr in table[i] DO
 *                 LOG "FIFO info from cacheManager:  Node key: " + curr.key
 *             END FOR
 *         END IF
 *     END FOR
 *     LOG "End of table"
 * END FUNCTION
 */
void HashTable::printTable() {
    logToFileAndConsole("Here are the Hash Table contents (" + std::to_string(numberOfItems) + " entries):");
    for (int i = 0; i < numberOfBuckets; ++i) {
        if (table[i] == nullptr) {
            logToFileAndConsole("Bucket " + std::to_string(i) + ": Empty");
        } else {
            logToFileAndConsole("Bucket " + std::to_string(i) + ": ");
            HashNode* curr = table[i];
            while (curr != nullptr) {
                logToFileAndConsole("FIFO info from cacheManager:  Node key: " + std::to_string(curr->key));
                curr = curr->next;
            }
        }
    }
    logToFileAndConsole("End of table");
}