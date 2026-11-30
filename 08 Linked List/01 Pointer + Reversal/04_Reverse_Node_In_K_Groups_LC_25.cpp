
/*
04_Reverse_Nodes_in_K_Group_LC_25.cpp

Question:
Reverse the linked list in groups of k nodes.
If the remaining group has fewer than k nodes,
keep those nodes unchanged.

Input:
head = [1, 2, 3, 4, 5, 6, 7, 8]
k = 3

Output:
[3, 2, 1, 6, 5, 4, 7, 8]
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

// Approach 1: Recursive
Node *reverseKGroupRecursive(Node *head, int k)
{
    if (head == nullptr || k <= 1)
    {
        return head;
    }

    // Check whether k nodes are available
    Node *temp = head;

    for (int i = 0; i < k; i++)
    {
        if (temp == nullptr)
        {
            return head;
        }

        temp = temp->next;
    }

    // Reverse the current group of k nodes
    Node *prev = nullptr;
    Node *curr = head;

    for (int i = 0; i < k; i++)
    {
        Node *next = curr->next;

        curr->next = prev;
        prev = curr;
        curr = next;
    }

    // Connect current group with recursively reversed remaining groups
    head->next = reverseKGroupRecursive(curr, k);

    return prev;
}

// Approach 2: Iterative
Node *reverseKGroupIterative(Node *head, int k)
{
    if (head == nullptr || k <= 1)
    {
        return head;
    }

    // Dummy node handles changes in the head
    Node dummy(0);
    dummy.next = head;

    Node *groupPrev = &dummy;

    while (true)
    {
        // Find the kth node of the current group
        Node *kth = groupPrev;

        for (int i = 0; i < k && kth != nullptr; i++)
        {
            kth = kth->next;
        }

        // Fewer than k nodes remain; keep them unchanged
        if (kth == nullptr)
        {
            break;
        }

        // Save the node after the current group
        Node *groupNext = kth->next;

        // Reverse the current group
        Node *prev = groupNext;
        Node *curr = groupPrev->next;

        while (curr != groupNext)
        {
            Node *next = curr->next;

            curr->next = prev;
            prev = curr;
            curr = next;
        }

        // Connect previous part to the reversed group
        Node *oldGroupStart = groupPrev->next;

        groupPrev->next = kth;

        // Move to the next group
        groupPrev = oldGroupStart;
    }

    return dummy.next;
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

// Create linked list
Node *createList()
{
    Node *head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);
    head->next->next->next->next->next = new Node(6);
    head->next->next->next->next->next->next = new Node(7);
    head->next->next->next->next->next->next->next = new Node(8);

    return head;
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
    int k = 3;

    // Recursive approach
    Node *head1 = createList();

    cout << "Original List: ";
    printList(head1);

    head1 = reverseKGroupRecursive(head1, k);

    cout << "Recursive Result: ";
    printList(head1);

    deleteList(head1);

    // Iterative approach
    Node *head2 = createList();

    head2 = reverseKGroupIterative(head2, k);

    cout << "Iterative Result: ";
    printList(head2);

    deleteList(head2);

    return 0;
}

/*
PATTERN USED:
Linked List + Group Reversal + Pointer Manipulation.

APPROACH 1: RECURSIVE

1. Check whether k nodes are available.
2. If fewer than k nodes remain, return head unchanged.
3. Reverse the first k nodes using prev, curr and next.
4. The original head becomes the tail of the reversed group.
5. Recursively reverse the remaining groups.
6. Connect the old head to the recursively reversed list.
7. Return prev as the new head.

RECURSIVE DRY RUN:

Input:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> NULL

k = 3

FIRST GROUP:

Check 3 nodes:
1, 2, 3

Reverse:
3 -> 2 -> 1

curr now points to 4.

Recursive call:
reverseKGroupRecursive(4, 3)

SECOND GROUP:

Check 3 nodes:
4, 5, 6

Reverse:
6 -> 5 -> 4

curr now points to 7.

Recursive call:
reverseKGroupRecursive(7, 3)

THIRD GROUP:

Remaining nodes:
7 -> 8 -> NULL

Only 2 nodes available, but k = 3.

Return head unchanged:
7 -> 8 -> NULL

BACKTRACKING:

At the second group:
head = 4
head->next = 7

Result:
6 -> 5 -> 4 -> 7 -> 8

At the first group:
head = 1
head->next = 6

Final Result:
3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 7 -> 8 -> NULL


APPROACH 2: ITERATIVE

1. Create a dummy node before the original head.
2. Initialize groupPrev = dummy.
3. Find the kth node of the current group.
4. If kth is NULL, stop because fewer than k nodes remain.
5. Save kth->next in groupNext.
6. Reverse the group using prev, curr and next.
7. Connect groupPrev to kth.
8. Move groupPrev to the old group starting node.
9. Repeat for the next group.
10. Return dummy.next.

ITERATIVE DRY RUN:

Input:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> NULL

k = 3

INITIAL:
dummy -> 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8

GROUP 1:

groupPrev = dummy
kth = 3
groupNext = 4

Initially:
prev = 4
curr = 1

Reverse:

1 -> 4
2 -> 1
3 -> 2

Result:
3 -> 2 -> 1 -> 4 -> 5 -> 6 -> 7 -> 8

Connect:
groupPrev->next = kth

Move:
groupPrev = oldGroupStart = 1

GROUP 2:

groupPrev = 1
kth = 6
groupNext = 7

Initially:
prev = 7
curr = 4

Reverse:

4 -> 7
5 -> 4
6 -> 5

Result:
3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 7 -> 8

Move:
groupPrev = oldGroupStart = 4

GROUP 3:

Remaining:
7 -> 8 -> NULL

Only 2 nodes are available.

kth becomes NULL.

Stop without reversing the remaining nodes.

FINAL RESULT:
3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 7 -> 8 -> NULL


COMPLEXITY ANALYSIS:

RECURSIVE:
Time Complexity: O(n)
Auxiliary Space: O(n/k) due to recursive calls.

ITERATIVE:
Time Complexity: O(n)
Auxiliary Space: O(1)

Note:
Both approaches reverse links without creating
new data nodes.
*/
