#include <bits/stdc++.h>
using namespace std;

// Node structure
struct Node
{
    int data;
    Node *next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

// Recursive traversal
void printList(Node *head)
{
    // Base Case:
    // Stop when we reach nullptr.
    if (head == nullptr)
        return;

    // Process current node.
    cout << head->data << " ";

    // Recursively process remaining nodes.
    printList(head->next);
}

// Iterative traversal for comparison
void printListIterative(Node *head)
{
    Node *curr = head;

    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
}

// Free dynamically allocated nodes
void deleteList(Node *head)
{
    while (head != nullptr)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    // Create linked list:
    // 10 -> 20 -> 30 -> nullptr

    Node *head = new Node(10);

    head->next = new Node(20);
    head->next->next = new Node(30);

    cout << "Recursive Traversal: ";
    printList(head);

    cout << endl;

    cout << "Iterative Traversal: ";
    printListIterative(head);

    cout << endl;

    // Release dynamically allocated memory.
    deleteList(head);

    head = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Linear Recursion on Linked List.

Main Idea:
1. Process the current node.
2. Recursively process the next node.

Base Case:
head == nullptr

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(n) due to recursion call stack.

Important:
Each recursive call receives the address
of the next node.
*/