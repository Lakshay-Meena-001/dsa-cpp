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

// Recursive insertion at a given position.
// Position is 0-based.
//
// Returns the possibly updated head.

Node *insertAtPosition(Node *head, int value, int position)
{
    // Base Case:
    // Insert at the current position 0.
    if (position == 0)
    {
        Node *newNode = new Node(value);

        newNode->next = head;

        return newNode;
    }

    // Invalid position:
    // Reached the end before reaching the target.
    if (head == nullptr)
    {
        return nullptr;
    }

    // Recursively insert in the remaining list.
    head->next = insertAtPosition(
        head->next,
        value,
        position - 1);

    // Return the current head.
    return head;
}

// Display linked list
void printList(Node *head)
{
    if (head == nullptr)
    {
        cout << "nullptr" << endl;
        return;
    }

    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "nullptr" << endl;
}

// Free dynamically allocated memory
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
    // 10 -> 20 -> 40 -> nullptr

    Node *head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(40);

    cout << "Original List: ";
    printList(head);

    // Insert 30 at index 2.
    head = insertAtPosition(head, 30, 2);

    cout << "After Insertion: ";
    printList(head);

    // Insert 5 at index 0.
    head = insertAtPosition(head, 5, 0);

    cout << "After Head Insertion: ";
    printList(head);

    deleteList(head);
    head = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Linear Recursion + Pointer Modification.

Main Idea:
1. Reach the required position recursively.
2. Create the new node at the base case.
3. Connect the new node to the remaining list.
4. Update previous nodes during recursion unwinding.

Base Case:
position == 0

Return Type:
Node* because the head may change.

Time Complexity:
O(position), worst case O(n).

Auxiliary Space Complexity:
O(position), worst case O(n).

Important:
Always capture the returned head.
*/