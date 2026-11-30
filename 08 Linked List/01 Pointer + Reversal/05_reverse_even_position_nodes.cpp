
/*
05_Reverse_Linked_List_Even_Positions.cpp

Question:
Reverse nodes at even positions in a linked list.
Odd-position nodes must maintain their original order.

Input:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL

Output:
1 -> 6 -> 3 -> 4 -> 5 -> 2 -> NULL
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

// Reverse nodes at even positions
Node *reverseEvenPositions(Node *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    // Separate odd-position and even-position nodes
    Node *odd = head;
    Node *even = head->next;

    Node *evenHead = even;

    while (even != nullptr && even->next != nullptr)
    {
        odd->next = even->next;
        odd = odd->next;

        even->next = odd->next;
        even = even->next;
    }

    // Terminate odd-position list
    odd->next = nullptr;

    // Reverse the even-position list
    Node *prev = nullptr;
    Node *curr = evenHead;

    while (curr != nullptr)
    {
        Node *next = curr->next;

        curr->next = prev;
        prev = curr;
        curr = next;
    }

    // Merge odd list with reversed even list
    odd = head;
    even = prev;

    while (even != nullptr)
    {
        Node *oddNext = odd->next;
        Node *evenNext = even->next;

        odd->next = even;
        even->next = oddNext;

        odd = oddNext;
        even = evenNext;
    }

    return head;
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
    head->next->next->next->next->next = new Node(6);

    cout << "Original List: ";
    printList(head);

    head = reverseEvenPositions(head);

    cout << "After Reversing Even Positions: ";
    printList(head);

    deleteList(head);

    return 0;
}

/*
PATTERN USED:
Linked List + Separation + Reversal + Merging.

APPROACH:
1. Separate odd and even position nodes.
2. Reverse the even-position list.
3. Merge both lists alternately.
4. Return the original head.

DRY RUN:

Input:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL


STEP 1: SEPARATE ODD AND EVEN NODES

Initially:
odd = 1
even = 2
evenHead = 2

Iteration 1:

odd->next = even->next
1->next = 3

odd = 3

even->next = odd->next
2->next = 4

even = 4

Current lists:
Odd:  1 -> 3 -> 5
Even: 2 -> 4 -> 6

Iteration 2:

odd = 3
even = 4

odd->next = even->next
3->next = 5

odd = 5

even->next = odd->next
4->next = 6

even = 6

Now even->next = NULL.
Loop stops.

Terminate odd list:
odd->next = NULL

Separate lists:

Odd:
1 -> 3 -> 5 -> NULL

Even:
2 -> 4 -> 6 -> NULL


STEP 2: REVERSE EVEN LIST

Initially:
prev = NULL
curr = 2

Iteration 1:

next = 4
2->next = NULL

prev = 2
curr = 4

Result:
2 -> NULL

Iteration 2:

next = 6
4->next = 2

prev = 4
curr = 6

Result:
4 -> 2 -> NULL

Iteration 3:

next = NULL
6->next = 4

prev = 6
curr = NULL

Final reversed even list:
6 -> 4 -> 2 -> NULL

Now:
odd = 1
even = 6


STEP 3: MERGE BOTH LISTS

Odd list:
1 -> 3 -> 5 -> NULL

Reversed even list:
6 -> 4 -> 2 -> NULL

Iteration 1:

odd = 1
even = 6

Save:
oddNext = 3
evenNext = 4

Connect:
1->next = 6
6->next = 3

Result:
1 -> 6 -> 3

Move:
odd = 3
even = 4


Iteration 2:

odd = 3
even = 4

Save:
oddNext = 5
evenNext = 2

Connect:
3->next = 4
4->next = 5

Result:
1 -> 6 -> 3 -> 4 -> 5

Move:
odd = 5
even = 2


Iteration 3:

odd = 5
even = 2

Save:
oddNext = NULL
evenNext = NULL

Connect:
5->next = 2
2->next = NULL

Final:
1 -> 6 -> 3 -> 4 -> 5 -> 2 -> NULL


EDGE CASE 1: ODD NUMBER OF NODES

Input:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

Odd list:
1 -> 3 -> 5 -> NULL

Even list:
2 -> 4 -> NULL

Reverse even list:
4 -> 2 -> NULL

Merge:
1 -> 4 -> 3 -> 2 -> 5 -> NULL


EDGE CASE 2: EMPTY LIST

Input:
NULL

Output:
NULL

The function returns head immediately.


EDGE CASE 3: SINGLE NODE

Input:
1 -> NULL

Output:
1 -> NULL

No reversal is required.


TIME COMPLEXITY:
O(n)

- Separation: O(n)
- Reversal: O(n)
- Merging: O(n)

Overall: O(n)

AUXILIARY SPACE COMPLEXITY:
O(1)

Only a constant number of pointers are used.
No additional linked list nodes are created.
*/
