
#include <iostream>
using namespace std;

/*
QUESTION:
Reverse a Linked List in groups of k nodes using Recursion.

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL

k = 3

OUTPUT:
3 -> 2 -> 1 -> 6 -> 5 -> 4 -> NULL

EXPLANATION:
1. First check whether k nodes are available.
2. If fewer than k nodes are available, return the list unchanged.
3. Reverse the current group of k nodes.
4. Recursively reverse the remaining groups.
5. Connect the current reversed group with the recursively reversed list.

Only complete groups of k nodes are reversed.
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


// Step 2: Reverse Linked List in Groups of K
ListNode *reverseKGroup(ListNode *head, int k)
{
    // Step 3: Base Case
    // If the list is empty or k is 1 or smaller,
    // no reversal is required.
    if (head == nullptr || k <= 1)
    {
        return head;
    }

    // Step 4: Check Whether K Nodes Are Available
    // Use temp to check the availability of k nodes
    // without modifying the original Linked List.
    ListNode *temp = head;

    for (int i = 0; i < k; i++)
    {
        // If fewer than k nodes are available,
        // leave the remaining Linked List unchanged.
        if (temp == nullptr)
        {
            return head;
        }

        temp = temp->next;
    }

    // Step 5: Reverse the Current K Nodes
    ListNode *prev = nullptr;
    ListNode *curr = head;

    for (int i = 0; i < k; i++)
    {
        // Store the next node before breaking the current link.
        ListNode *nextNode = curr->next;

        // Reverse the current node's link.
        curr->next = prev;

        // Move prev and curr one step forward.
        prev = curr;
        curr = nextNode;
    }

    // Step 6: Connect the Reversed Group with Remaining Groups
    // Original head is now the tail of the reversed group.
    // curr points to the first node of the remaining list.
    head->next = reverseKGroup(curr, k);

    // Step 7: Return the New Head of the Reversed Group
    // prev points to the first node of the current reversed group.
    return prev;
}


// Step 8: Print Linked List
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
    head->next->next->next->next->next = new ListNode(6);

    // Print Linked List before reversal
    cout << "Before: ";
    printList(head);

    // Reverse Linked List in groups of 3
    // Update head because the first group gets reversed.
    head = reverseKGroup(head, 3);

    // Print Linked List after reversal
    cout << "After: ";
    printList(head);

    return 0;
}


/*
DRY RUN:

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL

k = 3


FIRST GROUP:

Check whether 3 nodes are available.

Available nodes:
1, 2, 3

Reverse:

prev = NULL
curr = 1

Iteration 1:
nextNode = 2
1->next = NULL
prev = 1
curr = 2

Iteration 2:
nextNode = 3
2->next = 1
prev = 2
curr = 3

Iteration 3:
nextNode = 4
3->next = 2
prev = 3
curr = 4

Reversed Group:
3 -> 2 -> 1

Now recursively process:
4 -> 5 -> 6


SECOND GROUP:

Check whether 3 nodes are available.

Available nodes:
4, 5, 6

Reverse:

prev = NULL
curr = 4

Iteration 1:
nextNode = 5
4->next = NULL
prev = 4
curr = 5

Iteration 2:
nextNode = 6
5->next = 4
prev = 5
curr = 6

Iteration 3:
nextNode = NULL
6->next = 5
prev = 6
curr = NULL

Reversed Group:
6 -> 5 -> 4

Now recursively process:
NULL


THIRD RECURSIVE CALL:

curr = NULL

Base Case executes.

Return NULL.


RECURSION RETURNS:

Second Group:
4->next = NULL

Result:
6 -> 5 -> 4 -> NULL

First Group:
1->next = 6

Result:
3 -> 2 -> 1 -> 6 -> 5 -> 4 -> NULL


FINAL OUTPUT:

Before: 1 2 3 4 5 6
After: 3 2 1 6 5 4


COMPLEXITY:

Let n = Number of nodes.
Let k = Group size.

Time Complexity: O(n)
Every node is checked and processed a constant number of times.

Auxiliary Space: O(n/k)
Recursive calls are made once per complete group,
and each call occupies the call stack.

KEY CONCEPTS:

1. Check K Nodes:
   Ensure a complete group exists before reversing.

2. Reverse K Nodes:
   Use prev, curr and nextNode pointers.

3. Recursive Call:
   reverseKGroup(curr, k)

   Process the remaining groups.

4. Connect Groups:
   head->next = reverseKGroup(curr, k);

5. Return:
   prev is the new head of the current reversed group.

IMPORTANT:
If fewer than k nodes remain, those nodes are not reversed.
This implementation also handles k <= 1 by returning the original list.
*/
