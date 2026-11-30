
/*
01_Reverse_Linked_List.cpp

Question:
Reverse a singly linked list.

Input:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

Output:
5 -> 4 -> 3 -> 2 -> 1 -> NULL
*/

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

// Approach 1: Iterative
Node* reverseList(Node* head)
{
    Node* prev = nullptr;
    Node* curr = head;

    while (curr != nullptr)
    {
        Node* next = curr->next; // Save next node
        curr->next = prev;       // Reverse current link

        prev = curr;             // Move prev forward
        curr = next;             // Move curr forward
    }

    return prev; // New head
}

// Approach 2: Recursive
Node* reverseRecursive(Node* head)
{
    // Base case: Empty list or single node
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    Node* newHead = reverseRecursive(head->next);

    head->next->next = head; // Reverse current link
    head->next = nullptr;    // Remove old connection

    return newHead;
}

// Print linked list
void printList(Node* head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "NULL\n";
}

// Create linked list
Node* createList()
{
    Node* head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);

    return head;
}

// Free allocated memory
void deleteList(Node* head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    // Iterative approach
    Node* head1 = createList();

    cout << "Original List: ";
    printList(head1);

    head1 = reverseList(head1);

    cout << "Iterative Reverse: ";
    printList(head1);

    deleteList(head1);

    // Recursive approach
    Node* head2 = createList();

    head2 = reverseRecursive(head2);

    cout << "Recursive Reverse: ";
    printList(head2);

    deleteList(head2);

    return 0;
}

/*
Pattern Used:
Linked List + Pointer Manipulation.

ITERATIVE ALGORITHM:
1. Initialize prev = NULL and curr = head.
2. Save curr->next in next.
3. Reverse link: curr->next = prev.
4. Move prev = curr.
5. Move curr = next.
6. Repeat until curr becomes NULL.
7. Return prev as the new head.

RECURSIVE ALGORITHM:
1. Base case: Return head if list is empty
   or contains only one node.
2. Recursively reverse the remaining list.
3. Connect next node back to current node.
4. Remove the old forward connection.
5. Return newHead.

DRY RUN:
Original: 1 -> 2 -> 3 -> 4 -> 5 -> NULL
Reversed: 5 -> 4 -> 3 -> 2 -> 1 -> NULL

ITERATIVE:
Time Complexity: O(n)
Auxiliary Space: O(1)

RECURSIVE:
Time Complexity: O(n)
Auxiliary Space: O(n) due to recursion stack.
*/
