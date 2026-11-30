
/*
03_Swap_Nodes_in_Pairs_LC_24.cpp

Question:
Swap every two adjacent nodes in a linked list.
If one node remains, keep it unchanged.

Input:
head = [1, 2, 3, 4, 5]

Output:
[2, 1, 4, 3, 5]
*/

#include <iostream>
using namespace std;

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

// Swap every two adjacent nodes
Node *swapPairs(Node *head)
{
    // Empty list or single node
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    // Dummy node handles head changes
    Node *dummy = new Node(0);
    dummy->next = head;

    Node *prev = dummy;

    while (prev->next != nullptr && prev->next->next != nullptr)
    {
        Node *first = prev->next;
        Node *second = first->next;

        prev->next = second;        // Previous connects to second
        first->next = second->next; // First connects to remaining list
        second->next = first;       // Second connects to first

        prev = first; // Move to next pair's previous node
    }

    Node *newHead = dummy->next;

    delete dummy;

    return newHead;
}

// Print linked list
void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "NULL\n";
}

// Free allocated memory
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
    Node *head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);

    cout << "Original List: ";
    printList(head);

    head = swapPairs(head);

    cout << "After Swapping Pairs: ";
    printList(head);

    deleteList(head);

    return 0;
}

/*
PATTERN USED:
Linked List + Pointer Manipulation + Dummy Node.

APPROACH:
1. Create a dummy node before the original head.
2. Initialize prev = dummy.
3. Check whether two nodes are available.
4. first = prev->next.
5. second = first->next.
6. Connect prev to second.
7. Connect first to the remaining list.
8. Connect second to first.
9. Move prev to first.
10. Repeat until fewer than two nodes remain.
11. Return dummy->next.

DRY RUN:

Input:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

Initially:
dummy -> 1 -> 2 -> 3 -> 4 -> 5 -> NULL

prev = dummy

ITERATION 1:

first = prev->next  = 1
second = first->next = 2

Initial:
dummy -> 1 -> 2 -> 3 -> 4 -> 5

Operation 1:
prev->next = second

dummy -> 2
1 -> 2 -> 3 -> 4 -> 5

Operation 2:
first->next = second->next

1 -> 3 -> 4 -> 5

Operation 3:
second->next = first

2 -> 1

Result:
dummy -> 2 -> 1 -> 3 -> 4 -> 5 -> NULL

Move prev:
prev = first = 1

ITERATION 2:

Now:
prev = 1

first = prev->next = 3
second = first->next = 4

Initial:
2 -> 1 -> 3 -> 4 -> 5 -> NULL

Operation 1:
prev->next = second

1 -> 4

Operation 2:
first->next = second->next

3 -> 5

Operation 3:
second->next = first

4 -> 3

Result:
2 -> 1 -> 4 -> 3 -> 5 -> NULL

Move prev:
prev = first = 3

ITERATION 3:

Check while condition:

prev->next = 5
prev->next->next = NULL

Condition false.

Only one node remains, so it stays unchanged.

FINAL OUTPUT:
2 -> 1 -> 4 -> 3 -> 5 -> NULL

TIME COMPLEXITY:
O(n) - Each pair is processed once.

SPACE COMPLEXITY:
O(1) - Only a constant number of pointers
and one dummy node are used.
*/
