
#include <iostream>
using namespace std;

/*
QUESTION:
Reverse a Singly Linked List using Recursion.

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

OUTPUT:
5 -> 4 -> 3 -> 2 -> 1 -> NULL

EXPLANATION:
Recursion first reaches the last node.

While recursive calls return:
1. Reverse the link between the current node and its next node.
2. Break the old forward link.
3. Return the new head of the reversed Linked List.
*/


// Step 1: Create Linked List Node
struct ListNode
{
    int data;
    ListNode *next;

    ListNode(int value)
    {
        data = value;
        next = nullptr;
    }
};


// Step 2: Reverse Linked List Using Recursion
ListNode *reverseRecursive(ListNode *head)
{
    // Step 3: Base Case
    // If the list is empty or contains only one node,
    // it is already reversed.
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    // Step 4: Recursively Reverse the Remaining Linked List
    // First reverse all nodes after the current node.
    ListNode *newHead = reverseRecursive(head->next);

    // Step 5: Reverse the Link
    // Make the next node point back to the current node.
    head->next->next = head;

    // Step 6: Break the Old Forward Link
    // Prevent the Linked List from forming a cycle.
    head->next = nullptr;

    // Return the new head of the reversed Linked List.
    return newHead;
}


// Step 7: Print Linked List
void printList(ListNode *head)
{
    while (head != nullptr)
    {
        cout << head->data << " ";
        head = head->next;
    }

    cout << endl;
}


int main()
{
    // Create the original Linked List
    ListNode *head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);

    // Print Linked List before reversal
    cout << "Before: ";
    printList(head);

    // Reverse Linked List and update head
    head = reverseRecursive(head);

    // Print Linked List after reversal
    cout << "After: ";
    printList(head);

    return 0;
}


/*
DRY RUN:

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> NULL


RECURSIVE CALLS (GOING DOWN):

reverseRecursive(1)
    |
reverseRecursive(2)
    |
reverseRecursive(3)
    |
reverseRecursive(4)
    |
reverseRecursive(5)

At node 5:
head->next == NULL

Base Case executes.

Return node 5 as newHead.


RECURSION RETURNS (STACK UNWINDING):

CALL FOR NODE 4:

head = 4
head->next = 5

head->next->next = head

5->next = 4

head->next = NULL

Result:
5 -> 4


CALL FOR NODE 3:

head = 3
head->next = 4

4->next = 3

3->next = NULL

Result:
5 -> 4 -> 3


CALL FOR NODE 2:

head = 2
head->next = 3

3->next = 2

2->next = NULL

Result:
5 -> 4 -> 3 -> 2


CALL FOR NODE 1:

head = 1
head->next = 2

2->next = 1

1->next = NULL

Result:
5 -> 4 -> 3 -> 2 -> 1


FINAL OUTPUT:

Before: 1 2 3 4 5
After: 5 4 3 2 1


COMPLEXITY:

Time Complexity: O(n)
Every node is processed exactly once.

Auxiliary Space: O(n)
Recursive calls occupy the call stack.

KEY CONCEPTS:

1. reverseRecursive(head->next)
   Recursively reverses the remaining Linked List.

2. head->next->next = head
   Reverses the current link.

3. head->next = nullptr
   Breaks the old forward link.

4. return newHead
   Maintains the head of the reversed Linked List.

IMPORTANT:
Always update head using:

head = reverseRecursive(head);

Because the original last node becomes the new head.
*/
