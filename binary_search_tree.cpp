/**
 * @file binary_search_tree.cpp
 * @author Miles Collins
 * @brief Implementation file for the BinarySearchTree class containing iterative key operations, range queries, and traversals.
 *
 * @details Change Log:
 *   - 11/2026: Refactored BST methods for Milestone 5 Cache Manager integration using iterative stack/queue traversals
 *              and added DllNode* FIFO cross-referencing.
 *   - 12/02/2026: Added Doxygen documentation and pseudocode blocks for all methods.
 */

#include "binary_search_tree.h"
#include "milestone5.h"
#include <algorithm>
#include <queue>
#include <stack>
#include <iostream>

/**
 * @brief Constructs an empty Binary Search Tree.
 * Initializes the root pointer to nullptr.
 */
BinarySearchTree::BinarySearchTree() : root(nullptr) {}

/**
 * @brief Recursively deletes all nodes starting from the given node in post-order sequence.
 * @param node Pointer to the subtree root to delete.
 *
 * Pseudocode:
 * FUNCTION deleteTree(node):
 *     IF node is nullptr THEN RETURN
 *     deleteTree(node.left)
 *     deleteTree(node.right)
 *     FREE node
 * END FUNCTION
 */
void BinarySearchTree::deleteTree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

/**
 * @brief Clears all nodes from the tree and resets root to nullptr.
 *
 * Pseudocode:
 * FUNCTION clear():
 *     deleteTree(root)
 *     root = nullptr
 * END FUNCTION
 */
void BinarySearchTree::clear() {
    deleteTree(root);
    root = nullptr;
}

/**
 * @brief Checks if the tree contains any nodes.
 * @return True if root is nullptr; false otherwise.
 *
 * Pseudocode:
 * FUNCTION isEmpty():
 *     RETURN root == nullptr
 * END FUNCTION
 */
bool BinarySearchTree::isEmpty() const {
    return root == nullptr;
}

/**
 * @brief Retrieves the maximum height of the tree.
 * @return Height of the root node, or 0 if tree is empty.
 *
 * Pseudocode:
 * FUNCTION getHeightOfTree():
 *     RETURN getHeight(root)
 * END FUNCTION
 */
int BinarySearchTree::getHeightOfTree() const {
    return getHeight(root);
}

/**
 * @brief Helper function to compute the height of a subtree rooted at the given node.
 * @param node Pointer to the subtree root node.
 * @return Subtree height value, or 0 if node is nullptr.
 *
 * Pseudocode:
 * FUNCTION getHeight(node):
 *     IF node is nullptr THEN RETURN 0
 *     RETURN 1 + max(getHeight(node.left), getHeight(node.right))
 * END FUNCTION
 */
int BinarySearchTree::getHeight(TreeNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    return 1 + std::max(getHeight(node->left), getHeight(node->right));
}

/**
 * @brief Returns the total count of nodes in the tree.
 * @return Total number of nodes, or 0 if tree is empty.
 *
 * Pseudocode:
 * FUNCTION getNumberOfTreeNodes():
 *     IF root is nullptr THEN RETURN 0
 *     RETURN root.numberOfNodes
 * END FUNCTION
 */
int BinarySearchTree::getNumberOfTreeNodes() const {
    return (root == nullptr) ? 0 : root->numberOfNodes;
}

/**
 * @brief Iteratively inserts a new key and associated FIFO node pointer into the Binary Search Tree.
 * Updates ancestor heights and subtree node counts back up to the root using an explicit stack.
 * @param key The integer key to insert into the tree.
 * @param fifoNode Pointer to the corresponding DoublyLinkedList node.
 *
 * Pseudocode:
 * FUNCTION addToTree(key, fifoNode):
 *     IF root is nullptr THEN
 *         root = new TreeNode(key, 1, 1, nullptr, nullptr, fifoNode)
 *         RETURN
 *     END IF
 *     curr = root, parent = nullptr, path = empty stack
 *     WHILE curr is not nullptr DO
 *         IF key == curr.key THEN RETURN
 *         PUSH curr onto path
 *         parent = curr
 *         curr = (key < curr.key) ? curr.left : curr.right
 *     END WHILE
 *     ATTACH new TreeNode to parent.left or parent.right
 *     WHILE path is not empty DO
 *         ancestor = POP path
 *         UPDATE ancestor.height AND ancestor.numberOfNodes
 *     END WHILE
 * END FUNCTION
 */
void BinarySearchTree::addToTree(int key, DllNode* fifoNode) {
    if (root == nullptr) {
        root = new TreeNode(key, 1, 1, nullptr, nullptr, fifoNode);
        return;
    }

    std::stack<TreeNode*> path;
    TreeNode* curr = root;
    TreeNode* parent = nullptr;

    while (curr != nullptr) {
        if (key == curr->key) {
            return; // Key already exists;
        }
        path.push(curr);
        parent = curr;
        if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    TreeNode* newNode = new TreeNode(key, 1, 1, nullptr, nullptr, fifoNode);
    if (key < parent->key) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }

    // Update height and numberOfNodes back up to the root;
    while (!path.empty()) {
        TreeNode* ancestor = path.top();
        path.pop();

        int leftHeight = (ancestor->left != nullptr) ? ancestor->left->height : 0;
        int rightHeight = (ancestor->right != nullptr) ? ancestor->right->height : 0;
        ancestor->height = 1 + std::max(leftHeight, rightHeight);

        int leftCount = (ancestor->left != nullptr) ? ancestor->left->numberOfNodes : 0;
        int rightCount = (ancestor->right != nullptr) ? ancestor->right->numberOfNodes : 0;
        ancestor->numberOfNodes = 1 + leftCount + rightCount;
    }
}

/**
 * @brief Iteratively removes a specified key from the Binary Search Tree.
 * Handles nodes with zero, one, or two children (using in-order successor) and unwinds ancestor metadata.
 * @param key The integer key to remove.
 * @return True if key was successfully found and removed; false otherwise.
 *
 * Pseudocode:
 * FUNCTION removeNode(key):
 *     LOCATE target node curr while pushing ancestors onto path stack
 *     IF curr is nullptr THEN RETURN false
 *     IF curr has two children THEN
 *         FIND in-order successor (min of curr.right)
 *         COPY successor.key and successor.fifoNode into curr
 *         SET curr = successor, parent = successorParent
 *     END IF
 *     SPLICE curr's single child (if any) into parent or root
 *     FREE curr
 *     WHILE path is not empty DO
 *         ancestor = POP path
 *         UPDATE ancestor.height AND ancestor.numberOfNodes
 *     END WHILE
 *     RETURN true
 * END FUNCTION
 */
bool BinarySearchTree::removeNode(int key) {
    std::stack<TreeNode*> path;
    TreeNode* curr = root;
    TreeNode* parent = nullptr;

    // Locate the target node while recording the ancestor path;
    while (curr != nullptr && curr->key != key) {
        path.push(curr);
        parent = curr;
        if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    if (curr == nullptr) {
        return false; // Key not found in the tree;
    }

    // Two children: replace target with its in-order successor (smallest node in right subtree);
    if (curr->left != nullptr && curr->right != nullptr) {
        path.push(curr);
        TreeNode* successorParent = curr;
        TreeNode* successor = curr->right;

        while (successor->left != nullptr) {
            path.push(successor);
            successorParent = successor;
            successor = successor->left;
        }

        // Copy successor's key and FIFO node pointer into the target node;
        curr->key = successor->key;
        curr->fifoNode = successor->fifoNode;

        // Redirect curr and parent so the successor node (which has at most one right child) is deleted;
        curr = successor;
        parent = successorParent;
    }

    // Target node has at most one child, splice it around curr;
    TreeNode* child = (curr->left != nullptr) ? curr->left : curr->right;
    if (parent == nullptr) {
        root = child;
    } else if (parent->left == curr) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    delete curr;

    // Unwind the ancestor path to recalculate height and subtree node counts;
    while (!path.empty()) {
        TreeNode* ancestor = path.top();
        path.pop();

        int leftHeight = (ancestor->left != nullptr) ? ancestor->left->height : 0;
        int rightHeight = (ancestor->right != nullptr) ? ancestor->right->height : 0;
        ancestor->height = 1 + std::max(leftHeight, rightHeight);

        int leftCount = (ancestor->left != nullptr) ? ancestor->left->numberOfNodes : 0;
        int rightCount = (ancestor->right != nullptr) ? ancestor->right->numberOfNodes : 0;
        ancestor->numberOfNodes = 1 + leftCount + rightCount;
    }

    return true;
}

/**
 * @brief Searches the tree for a specific key using an iterative approach.
 * @param key The integer key to locate.
 * @return True if key is found; false otherwise.
 *
 * Pseudocode:
 * FUNCTION contains(key):
 *     curr = root
 *     WHILE curr is not nullptr DO
 *         IF key == curr.key THEN RETURN true
 *         ELSE IF key < curr.key THEN curr = curr.left
 *         ELSE curr = curr.right
 *     END WHILE
 *     RETURN false
 * END FUNCTION
 */
bool BinarySearchTree::contains(int key) const {
    TreeNode* curr = root;
    while (curr != nullptr) {
        if (key == curr->key) {
            return true; // Key found in the tree;
        } else if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return false; // Key not found in the tree;
}

/**
 * @brief Prints all keys within the inclusive range [low, high] in ascending order using iterative pruning.
 * @param low Lower bound of the key range.
 * @param high Upper bound of the key range.
 *
 * Pseudocode:
 * FUNCTION printRange(low, high):
 *     LOG header with low and high bounds
 *     s = empty stack, curr = root
 *     WHILE curr is not nullptr OR s is not empty DO
 *         WHILE curr is not nullptr DO
 *             PUSH curr onto s
 *             curr = (curr.key > low) ? curr.left : nullptr
 *         END WHILE
 *         curr = POP s
 *         IF low <= curr.key <= high THEN LOG curr.key
 *         curr = (curr.key < high) ? curr.right : nullptr
 *     END WHILE
 *     LOG footer
 * END FUNCTION
 */
void BinarySearchTree::printRange(int low, int high) {
    logToFileAndConsole("In BinarySearchTree::printRange here are the keys from low: " +
                        std::to_string(low) + " to high: " + std::to_string(high));

    std::stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr != nullptr || !s.empty()) {
        while (curr != nullptr) {
            s.push(curr);
            if (curr->key > low) {
                curr = curr->left;
            } else {
                curr = nullptr;
            }
        }

        curr = s.top();
        s.pop();

        if (curr->key >= low && curr->key <= high) {
            logToFileAndConsole(std::to_string(curr->key));
        }

        if (curr->key < high) {
            curr = curr->right;
        } else {
            curr = nullptr;
        }
    }

    logToFileAndConsole("");
    logToFileAndConsole("End of printRange");
}

/**
 * @brief Performs a breadth-first level-order traversal using a FIFO queue.
 *
 * Pseudocode:
 * FUNCTION printBreadthFirst():
 *     LOG "Performing Breadth First traversal"
 *     IF root is nullptr THEN RETURN
 *     q = queue with root
 *     WHILE q is not empty DO
 *         curr = DEQUEUE q
 *         LOG "Node key: " + curr.key
 *         IF curr.left is not nullptr THEN ENQUEUE curr.left
 *         IF curr.right is not nullptr THEN ENQUEUE curr.right
 *     END WHILE
 * END FUNCTION
 */
void BinarySearchTree::printBreadthFirst() const {
    logToFileAndConsole("Performing Breadth First traversal");
    if (root == nullptr) {
        return;
    }

    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* curr = q.front();
        q.pop();

        logToFileAndConsole("Node key: " + std::to_string(curr->key));

        if (curr->left != nullptr) {
            q.push(curr->left);
        }
        if (curr->right != nullptr) {
            q.push(curr->right);
        }
    }
}

/**
 * @brief Performs a depth-first traversal by delegating to pre-order traversal.
 *
 * Pseudocode:
 * FUNCTION printDepthFirst():
 *     LOG "Performing Depth First via PreOrder traversal"
 *     printPreOrder()
 * END FUNCTION
 */
void BinarySearchTree::printDepthFirst() const {
    logToFileAndConsole("Performing Depth First via PreOrder traversal");
    printPreOrder();
}

/**
 * @brief Performs an iterative in-order traversal (Left, Root, Right) using a stack.
 *
 * Pseudocode:
 * FUNCTION printInOrder():
 *     LOG "Performing in-order traversal"
 *     s = empty stack, curr = root
 *     WHILE curr is not nullptr OR s is not empty DO
 *         WHILE curr is not nullptr DO
 *             PUSH curr onto s
 *             curr = curr.left
 *         END WHILE
 *         curr = POP s
 *         LOG "Node key: " + curr.key
 *         curr = curr.right
 *     END WHILE
 *     LOG "End of binary search tree"
 * END FUNCTION
 */
void BinarySearchTree::printInOrder() const {
    logToFileAndConsole("");
    logToFileAndConsole("Performing in-order traversal");

    std::stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr != nullptr || !s.empty()) {
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->left;
        }
        curr = s.top();
        s.pop();

        logToFileAndConsole("Node key: " + std::to_string(curr->key));
        curr = curr->right;
    }

    logToFileAndConsole("End of binary search tree");
}

/**
 * @brief Performs an iterative reverse-order traversal (Right, Root, Left) using a stack.
 *
 * Pseudocode:
 * FUNCTION printReverseOrder():
 *     LOG "Performing reverse-order traversal"
 *     s = empty stack, curr = root
 *     WHILE curr is not nullptr OR s is not empty DO
 *         WHILE curr is not nullptr DO
 *             PUSH curr onto s
 *             curr = curr.right
 *         END WHILE
 *         curr = POP s
 *         LOG "Node key: " + curr.key
 *         curr = curr.left
 *     END WHILE
 *     LOG "End of binary search tree"
 * END FUNCTION
 */
void BinarySearchTree::printReverseOrder() const {
    logToFileAndConsole("");
    logToFileAndConsole("Performing reverse-order traversal");

    std::stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr != nullptr || !s.empty()) {
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->right;
        }
        curr = s.top();
        s.pop();

        logToFileAndConsole("Node key: " + std::to_string(curr->key));
        curr = curr->left;
    }

    logToFileAndConsole("End of binary search tree");
}

/**
 * @brief Performs an iterative post-order traversal (Left, Right, Root) using two stacks.
 *
 * Pseudocode:
 * FUNCTION printPostOrder():
 *     LOG "Performing Post-order traversal"
 *     IF root is nullptr THEN RETURN
 *     s1 = stack with root, s2 = empty stack
 *     WHILE s1 is not empty DO
 *         curr = POP s1
 *         PUSH curr onto s2
 *         IF curr.left is not nullptr THEN PUSH curr.left onto s1
 *         IF curr.right is not nullptr THEN PUSH curr.right onto s1
 *     END WHILE
 *     WHILE s2 is not empty DO
 *         LOG "Node key: " + POP(s2).key
 *     END WHILE
 * END FUNCTION
 */
void BinarySearchTree::printPostOrder() const {
    logToFileAndConsole("Performing Post-order traversal");
    if (root == nullptr) {
        return;
    }

    std::stack<TreeNode*> s1;
    std::stack<TreeNode*> s2;
    s1.push(root);

    while (!s1.empty()) {
        TreeNode* curr = s1.top();
        s1.pop();
        s2.push(curr);

        if (curr->left != nullptr) {
            s1.push(curr->left);
        }
        if (curr->right != nullptr) {
            s1.push(curr->right);
        }
    }

    while (!s2.empty()) {
        logToFileAndConsole("Node key: " + std::to_string(s2.top()->key));
        s2.pop();
    }
}

/**
 * @brief Performs an iterative pre-order traversal (Root, Left, Right) using a stack.
 *
 * Pseudocode:
 * FUNCTION printPreOrder():
 *     LOG "Performing Pre-order traversal"
 *     IF root is nullptr THEN RETURN
 *     s = stack with root
 *     WHILE s is not empty DO
 *         curr = POP s
 *         LOG "Node key: " + curr.key
 *         IF curr.right is not nullptr THEN PUSH curr.right onto s
 *         IF curr.left is not nullptr THEN PUSH curr.left onto s
 *     END WHILE
 * END FUNCTION
 */
void BinarySearchTree::printPreOrder() const {
    logToFileAndConsole("Performing Pre-order traversal");
    if (root == nullptr) {
        return;
    }

    std::stack<TreeNode*> s;
    s.push(root);

    while (!s.empty()) {
        TreeNode* curr = s.top();
        s.pop();

        logToFileAndConsole("Node key: " + std::to_string(curr->key));

        // Push right first so left is popped and processed first
        if (curr->right != nullptr) {
            s.push(curr->right);
        }
        if (curr->left != nullptr) {
            s.push(curr->left);
        }
    }
}