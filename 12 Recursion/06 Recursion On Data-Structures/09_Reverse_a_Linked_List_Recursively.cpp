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

// Recursive linked list reversal.
Node *reverseList(Node *head)
{
    // Base Case:
    // Empty list or single node.
    if (head == nullptr || head->next == nullptr)
        return head;

    // Recursively reverse the remaining list.
    Node *newHead = reverseList(head->next);

    // Reverse the connection between
    // current node and its next node.
    head->next->next = head;

    // Remove the old forward connection.
    head->next = nullptr;

    // Return the new head.
    return newHead;
}

// Iterative reversal for comparison.
Node *reverseIterative(Node *head)
{
    Node *prev = nullptr;
    Node *curr = head;

    while (curr != nullptr)
    {
        Node *nextNode = curr->next;

        curr->next = prev;

        prev = curr;
        curr = nextNode;
    }

    return prev;
}

// Display linked list.
void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "nullptr" << endl;
}

// Free allocated memory.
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
    // 10 -> 20 -> 30 -> 40 -> nullptr

    Node *head = new Node(10);

    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);

    cout << "Original List: ";
    printList(head);

    // Reverse recursively.
    head = reverseList(head);

    cout << "Reversed List: ";
    printList(head);

    // Release all allocated nodes.
    deleteList(head);
    head = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Recursion + Pointer Reversal + Unwinding.

Main Idea:
1. Recursively reverse the remaining list.
2. Reverse the connection between current
   node and its next node.
3. Set current node's next to nullptr.
4. Return the new head.

Base Case:
head == nullptr OR head->next == nullptr

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(n)

Important:
head->next->next = head;
head->next = nullptr;
*/