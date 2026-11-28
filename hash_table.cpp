#include "hash_table.h"
#include "milestone5.h"
#include <iostream>

HashNode** HashTable::getTable() {
    return table;
}

int HashTable::calculateHashCode(int key) {
    if (numberOfBuckets <= 0) {
        return 0;
    }
    int mod = key % numberOfBuckets;
    return (mod < 0) ? (mod + numberOfBuckets) : (mod);
}

bool HashTable::isEmpty() {
    if (numberOfItems <= 0) {
        return true;
    }
}

int HashTable::getNumberOfItems() {
    return numberOfItems;
}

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

bool HashTable::contains(int key) {
    return getItem(key);
}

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