
/*
02_Reverse_Linked_List_II_LC_92.cpp

Question:
Reverse the linked list from position left to right.
Positions are 1-based.

Input:
head = [1, 2, 3, 4, 5]
left = 2, right = 4

Output:
[1, 4, 3, 2, 5]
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

// Reverse linked list between positions left and right
Node *reverseBetween(Node *head, int left, int right)
{
    // Empty list or no reversal required
    if (head == nullptr || left == right)
    {
        return head;
    }

    // Dummy node handles reversal starting from position 1
    Node *dummy = new Node(0);
    dummy->next = head;

    // Move prev to the node just before left
    Node *prev = dummy;

    for (int i = 1; i < left; i++)
    {
        prev = prev->next;
    }

    // curr remains at the first node of the reversal section
    Node *curr = prev->next;

    // Move the next node to the beginning of the section
    for (int i = 0; i < right - left; i++)
    {
        Node *next = curr->next; // Pick next node
        curr->next = next->next; // Remove next from current position
        next->next = prev->next; // Insert next before curr
        prev->next = next;       // Connect previous part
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

    int left = 2;
    int right = 4;

    cout << "Original List: ";
    printList(head);

    head = reverseBetween(head, left, right);

    cout << "After Reversal: ";
    printList(head);

    deleteList(head);

    return 0;
}

/*
PATTERN USED:
Linked List + Pointer Manipulation + Head Insertion.

APPROACH:
1. Create a dummy node before the original head.
2. Move prev to the node just before left.
3. Keep curr at the first node of the section.
4. Repeatedly take the node after curr.
5. Remove that node from its current position.
6. Insert it immediately after prev.
7. Repeat right - left times.
8. Return dummy->next.

DRY RUN:

Input:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

left = 2
right = 4

STEP 1: CREATE DUMMY NODE

dummy -> 0 -> 1 -> 2 -> 3 -> 4 -> 5 -> NULL

STEP 2: POSITION prev

prev starts at dummy.

Loop:
i = 1
prev = prev->next

Now:
prev points to node 1.

STEP 3: POSITION curr

curr = prev->next

Now:
prev -> 1
curr -> 2

Original list:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

Reversal section:
    2 -> 3 -> 4

STEP 4: HEAD INSERTION

Loop runs:
right - left = 4 - 2 = 2 times.

ITERATION 1:

Initially:
prev = 1
curr = 2
next = 3

Operation 1:
next = curr->next

next points to 3.

Operation 2:
curr->next = next->next

2->next = 4

Now:
1 -> 2 -> 4 -> 5 -> NULL
     3 (temporarily disconnected)

Operation 3:
next->next = prev->next

3->next = 2

Operation 4:
prev->next = next

1->next = 3

Result:
1 -> 3 -> 2 -> 4 -> 5 -> NULL

Pointer positions:
prev = 1
curr = 2
next = 3

IMPORTANT:
curr remains at node 2.
It does not move forward.

ITERATION 2:

Initially:
prev = 1
curr = 2
next = 4

Operation 1:
next = curr->next

next points to 4.

Operation 2:
curr->next = next->next

2->next = 5

Now:
1 -> 3 -> 2 -> 5 -> NULL
          4 (temporarily disconnected)

Operation 3:
next->next = prev->next

4->next = 3

Operation 4:
prev->next = next

1->next = 4

Result:
1 -> 4 -> 3 -> 2 -> 5 -> NULL

STEP 5: RETURN NEW HEAD

newHead = dummy->next

newHead points to node 1.

Final Output:
1 -> 4 -> 3 -> 2 -> 5 -> NULL

TIME COMPLEXITY:
O(n) to reach the node before left.
O(right - left) for reversal.
Overall O(n).

SPACE COMPLEXITY:
O(1) auxiliary space.
Only a constant number of pointers are used.
*/
