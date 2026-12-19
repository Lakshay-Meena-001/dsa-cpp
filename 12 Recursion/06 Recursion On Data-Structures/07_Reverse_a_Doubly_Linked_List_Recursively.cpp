#include <bits/stdc++.h>
using namespace std;

// Doubly Linked List Node
struct Node
{
    int data;
    Node *prev;
    Node *next;

    Node(int value)
    {
        data = value;
        prev = nullptr;
        next = nullptr;
    }
};

// Recursively reverse a Doubly Linked List.
// Returns the new head.

Node *reverseDLL(Node *curr)
{
    // Base Case:
    // Empty list.
    if (curr == nullptr)
        return nullptr;

    // Swap prev and next.
    swap(curr->prev, curr->next);

    // If old next was nullptr,
    // current node was the original tail.
    // It is now the new head.
    if (curr->prev == nullptr)
        return curr;

    // Move to the original next node.
    // After swapping, it is curr->prev.
    return reverseDLL(curr->prev);
}

// Print DLL in forward direction.
void printForward(Node *head)
{
    Node *curr = head;

    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }

    cout << endl;
}

// Print DLL in backward direction.
void printBackward(Node *tail)
{
    Node *curr = tail;

    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->prev;
    }

    cout << endl;
}

// Find the tail.
Node *getTail(Node *head)
{
    if (head == nullptr)
        return nullptr;

    while (head->next != nullptr)
        head = head->next;

    return head;
}

// Free allocated memory.
void deleteDLL(Node *head)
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
    // 10 <-> 20 <-> 30 <-> 40

    Node *head = new Node(10);

    Node *second = new Node(20);
    Node *third = new Node(30);
    Node *fourth = new Node(40);

    head->next = second;
    second->prev = head;

    second->next = third;
    third->prev = second;

    third->next = fourth;
    fourth->prev = third;

    cout << "Original DLL: ";
    printForward(head);

    // Reverse the DLL.
    head = reverseDLL(head);

    cout << "Reversed DLL: ";
    printForward(head);

    cout << "Backward Traversal: ";
    printBackward(getTail(head));

    // Free memory.
    deleteDLL(head);
    head = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Recursion + Two-way Pointer Swapping.

Main Idea:
1. Swap prev and next of current node.
2. Move to the original next node.
3. Return the original tail as new head.

Base Case:
curr == nullptr

New Head:
Original tail node.

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(n)

Important:
After swapping, original next is curr->prev.
*/