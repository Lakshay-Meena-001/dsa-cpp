
#include <iostream>
using namespace std;

/*
QUESTION:
Merge two sorted Singly Linked Lists into one sorted Linked List
using Recursion.

INPUT:
list1 = 1 -> 3 -> 5 -> NULL
list2 = 2 -> 4 -> 6 -> NULL

OUTPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL

EXPLANATION:
Compare the first nodes of both Linked Lists.

1. Choose the smaller node.
2. Recursively merge the remaining nodes.
3. Connect the chosen node to the merged result.
4. If either list becomes NULL, return the remaining list.

No new data nodes are created. Existing nodes are rearranged.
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


// Step 2: Merge Two Sorted Linked Lists Using Recursion
ListNode *mergeRecursive(ListNode *list1, ListNode *list2)
{
    // Step 3: Base Case 1
    // If the first list is empty, return the remaining second list.
    if (list1 == nullptr)
    {
        return list2;
    }

    // Step 4: Base Case 2
    // If the second list is empty, return the remaining first list.
    if (list2 == nullptr)
    {
        return list1;
    }

    // Step 5: Compare the First Nodes of Both Lists
    if (list1->data <= list2->data)
    {
        // Choose the smaller node from list1.
        // Recursively merge the remaining part of list1 with list2.
        list1->next = mergeRecursive(list1->next, list2);

        // Return list1 as the head of the merged result.
        return list1;
    }
    else
    {
        // Choose the smaller node from list2.
        // Recursively merge list1 with the remaining part of list2.
        list2->next = mergeRecursive(list1, list2->next);

        // Return list2 as the head of the merged result.
        return list2;
    }
}


// Step 6: Print Linked List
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
    // Create First Sorted Linked List
    ListNode *list1 = new ListNode(1);
    list1->next = new ListNode(3);
    list1->next->next = new ListNode(5);

    // Create Second Sorted Linked List
    ListNode *list2 = new ListNode(2);
    list2->next = new ListNode(4);
    list2->next->next = new ListNode(6);

    // Merge both Linked Lists using Recursion
    ListNode *head = mergeRecursive(list1, list2);

    // Print the merged Linked List
    cout << "Merged List: ";
    printList(head);

    return 0;
}


/*
DRY RUN:

INPUT:
list1 = 1 -> 3 -> 5 -> NULL
list2 = 2 -> 4 -> 6 -> NULL


RECURSIVE CALLS (GOING DOWN):

CALL 1:
Compare 1 and 2.

1 <= 2
Choose 1.

mergeRecursive(3, 2)


CALL 2:
Compare 3 and 2.

3 > 2
Choose 2.

mergeRecursive(3, 4)


CALL 3:
Compare 3 and 4.

3 <= 4
Choose 3.

mergeRecursive(5, 4)


CALL 4:
Compare 5 and 4.

5 > 4
Choose 4.

mergeRecursive(5, 6)


CALL 5:
Compare 5 and 6.

5 <= 6
Choose 5.

mergeRecursive(NULL, 6)


CALL 6:
list1 == NULL

Base Case executes.

Return remaining list:
6 -> NULL


RECURSION RETURNS (STACK UNWINDING):

CALL 5:
5->next = 6

Result:
5 -> 6


CALL 4:
4->next = 5

Result:
4 -> 5 -> 6


CALL 3:
3->next = 4

Result:
3 -> 4 -> 5 -> 6


CALL 2:
2->next = 3

Result:
2 -> 3 -> 4 -> 5 -> 6


CALL 1:
1->next = 2

Result:
1 -> 2 -> 3 -> 4 -> 5 -> 6


FINAL OUTPUT:

Merged List: 1 2 3 4 5 6


COMPLEXITY:

Let n = Number of nodes in list1.
Let m = Number of nodes in list2.

Time Complexity: O(n + m)
Each node is processed exactly once.

Auxiliary Space: O(n + m)
Recursive calls occupy the call stack.

KEY CONCEPTS:

1. Compare:
   list1->data <= list2->data

2. Recursive Merge:
   list1->next = mergeRecursive(list1->next, list2);

3. Connect:
   Attach the recursively merged result to the chosen node.

4. Base Case:
   Return the remaining list when either list becomes NULL.

IMPORTANT:
Both input Linked Lists must already be sorted
in ascending order for this algorithm to work correctly.
*/
