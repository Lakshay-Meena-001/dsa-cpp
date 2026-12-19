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

// Recursively deletes the node at index k.
// Indexing is 0-based.
// Returns the updated head.

Node *deleteKthNode(Node *head, int k)
{
    // Base Case 1:
    // Empty list or invalid position.
    if (head == nullptr)
        return nullptr;

    // Base Case 2:
    // Current node is the target.
    if (k == 0)
    {
        Node *newHead = head->next;

        // Free the target node.
        delete head;

        return newHead;
    }

    // Recursively delete from the remaining list.
    head->next = deleteKthNode(head->next, k - 1);

    // Return the current head.
    return head;
}

// Display linked list
void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "nullptr" << endl;
}

// Free all remaining nodes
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

    int k = 2;

    head = deleteKthNode(head, k);

    cout << "After Deletion: ";
    printList(head);

    // Release remaining memory.
    deleteList(head);
    head = nullptr;

    return 0;
}

/*
THEORY:

Pattern:
Linear Recursion + Pointer Reconnection.

Main Idea:
1. Traverse recursively until index k.
2. Delete the target node.
3. Return its next node.
4. Reconnect previous nodes during unwinding.

Base Case:
k == 0

Return Type:
Node* because the head may change.

Time Complexity:
O(k), worst case O(n).

Auxiliary Space Complexity:
O(k), worst case O(n).

Memory Management:
Delete the removed node to prevent memory leaks.
*/