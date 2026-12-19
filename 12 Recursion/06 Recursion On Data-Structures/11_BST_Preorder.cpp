#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Node
{
public:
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

// Build BST from preorder using valid ranges
Node *buildBST(
    const vector<int> &preorder,
    int &index,
    long long low,
    long long high)
{
    // All preorder elements are processed
    if (index >= preorder.size())
        return nullptr;

    int value = preorder[index];

    // Current value does not belong to this subtree
    if (value <= low || value >= high)
        return nullptr;

    // Create current node
    Node *root = new Node(value);

    // Consume current preorder element
    index++;

    // Construct left subtree
    root->left = buildBST(preorder, index, low, value);

    // Construct right subtree
    root->right = buildBST(preorder, index, value, high);

    return root;
}

// Print leaf nodes
void printLeafNodes(Node *root)
{
    if (root == nullptr)
        return;

    // Current node is a leaf
    if (root->left == nullptr && root->right == nullptr)
    {
        cout << root->data << " ";
        return;
    }

    printLeafNodes(root->left);
    printLeafNodes(root->right);
}

// Free allocated memory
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
    vector<int> preorder = {10, 5, 1, 7, 40, 50};

    int index = 0;

    Node *root = buildBST(
        preorder,
        index,
        LLONG_MIN,
        LLONG_MAX);

    cout << "Leaf nodes: ";
    printLeafNodes(root);

    cout << endl;

    deleteTree(root);

    return 0;
}