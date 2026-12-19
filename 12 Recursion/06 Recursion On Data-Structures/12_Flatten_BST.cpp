#include <iostream>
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

// Convert BST into sorted linked list
void flattenBST(Node *root, Node *&head, Node *&prev)
{
    // Base case
    if (root == nullptr)
        return;

    // Step 1: Process left subtree
    flattenBST(root->left, head, prev);

    // Step 2: Process current node

    if (prev == nullptr)
    {
        // First node of the linked list
        head = root;
    }
    else
    {
        // Connect previous node to current node
        prev->right = root;
    }

    // Linked list will use only right pointers
    root->left = nullptr;

    // Update previous node
    prev = root;

    // Step 3: Process right subtree
    flattenBST(root->right, head, prev);
}

// Print flattened linked list
void printList(Node *head)
{
    Node *curr = head;

    while (curr != nullptr)
    {
        cout << curr->data << " -> ";
        curr = curr->right;
    }

    cout << "nullptr\n";
}

// Free linked list memory
void deleteList(Node *head)
{
    while (head != nullptr)
    {
        Node *nextNode = head->right;
        delete head;
        head = nextNode;
    }
}

int main()
{
    // Construct BST
    Node *root = new Node(10);

    root->left = new Node(5);
    root->right = new Node(15);

    root->left->left = new Node(2);
    root->left->right = new Node(7);

    root->right->right = new Node(20);

    Node *head = nullptr;
    Node *prev = nullptr;

    flattenBST(root, head, prev);

    cout << "Flattened BST:\n";
    printList(head);

    // All original nodes are now part of the list
    deleteList(head);

    return 0;
}