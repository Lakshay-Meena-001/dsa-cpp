#include <bits/stdc++.h>
using namespace std;

// Binary Tree Node
struct Node
{
    int data;

    Node *left;
    Node *right;

    Node(int value)
    {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

// Print all leaf nodes.
void printLeafNodes(Node *root)
{
    // Base Case:
    // Empty tree or empty subtree.
    if (root == nullptr)
        return;

    // Check whether current node is a leaf.
    if (root->left == nullptr && root->right == nullptr)
    {
        cout << root->data << " ";
        return;
    }

    // Explore left subtree.
    printLeafNodes(root->left);

    // Explore right subtree.
    printLeafNodes(root->right);
}

// Count total leaf nodes.
int countLeafNodes(Node *root)
{
    // Empty tree has zero leaf nodes.
    if (root == nullptr)
        return 0;

    // Current node is a leaf.
    if (root->left == nullptr &&
        root->right == nullptr)
    {
        return 1;
    }

    // Count leaves in both subtrees.
    return countLeafNodes(root->left) +
           countLeafNodes(root->right);
}

// Free dynamically allocated tree nodes.
void deleteTree(Node *root)
{
    if (root == nullptr)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

int main()
{
    /*
             1
           /   \
          2     3
         / \     \
        4   5     6
    */

    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);

    root->right->right = new Node(6);

    cout << "Leaf Nodes: ";
    printLeafNodes(root);

    cout << endl;

    cout << "Total Leaf Nodes: "
         << countLeafNodes(root) << endl;

    deleteTree(root);
    root = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Binary Tree Recursion.

Leaf Condition:
root->left == nullptr &&
root->right == nullptr

Main Idea:
1. Stop if current node is nullptr.
2. Check whether current node is a leaf.
3. If leaf, process it.
4. Otherwise, recursively explore
   left and right subtrees.

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(h)

Where:
n = number of nodes
h = height of the tree
*/