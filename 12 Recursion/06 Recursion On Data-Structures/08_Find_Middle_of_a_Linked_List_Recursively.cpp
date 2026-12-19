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

// Calculate linked list length recursively.
int getLength(Node *head)
{
    // Base Case
    if (head == nullptr)
    {
        return 0;
    }
    return 1 + getLength(head->next);
}

// Return node at a given index.
Node *getNodeAtIndex(Node *head, int index)
{
    // Base Case:
    // Invalid position.
    if (head == nullptr)
        return nullptr;

    // Target node found.
    if (index == 0)
        return head;

    return getNodeAtIndex(head->next, index - 1);
}

// Find middle node.
Node *findMiddle(Node *head)
{
    if (head == nullptr)
    {
        return nullptr;
    }

    int length = getLength(head);

    int middleIndex = length / 2;

    return getNodeAtIndex(head, middleIndex);
}

// Print linked list.
void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "nullptr\n";
}

// Free memory.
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
    // Create:
    // 10 -> 20 -> 30 -> 40 -> 50

    Node *head = new Node(10);

    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);
    head->next->next->next->next = new Node(50);

    cout << "Linked List: ";
    printList(head);

    Node *middle = findMiddle(head);

    if (middle != nullptr)
    {
        cout << "Middle Node: " << middle->data << endl;
    }
    else
    {
        cout << "List is empty\n";
    }

    deleteList(head);
    head = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Recursion + Length Counting + Index Traversal.

Steps:
1. Calculate total length.
2. Calculate middle index.
3. Recursively reach the middle node.

Middle index:
n / 2

Even-sized list:
Returns second middle node.

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(n)
*/