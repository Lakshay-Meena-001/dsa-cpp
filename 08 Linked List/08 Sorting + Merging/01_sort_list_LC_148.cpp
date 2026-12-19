
#include <iostream>
using namespace std;

/*
QUESTION:
Sort a Singly Linked List using Merge Sort.

INPUT:
4 -> 2 -> 1 -> 3 -> NULL

OUTPUT:
1 -> 2 -> 3 -> 4 -> NULL

EXPLANATION:
Merge Sort follows Divide and Conquer.

1. Find the middle of the Linked List.
2. Split it into two halves.
3. Recursively sort both halves.
4. Merge both sorted halves into one sorted Linked List.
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

class Solution
{
public:
    // Step 2: Merge Two Sorted Linked Lists
    ListNode *merge(ListNode *left, ListNode *right)
    {
        // Dummy node provides the starting point of the merged list.
        ListNode * dummy = new ListNode(0);

        // Tail always points to the last node of the merged list.
        ListNode *tail = dummy;

        // Compare nodes and attach the smaller node to the merged list.
        while (left != nullptr && right != nullptr)
        {
            if (left->data <= right->data)
            {
                tail->next = left;
                left = left->next;
            }
            else
            {
                tail->next = right;
                right = right->next;
            }

            // Move tail to the newly attached node.
            tail = tail->next;
        }

        // Attach the remaining nodes of either list.
        if (left != nullptr)
        {
            tail->next = left;
        }

        if (right != nullptr)
        {
            tail->next = right;
        }

        // Return the actual head, skipping the dummy node.
        return dummy->next;
    }

    // Step 3: Find Middle and Split the Linked List
    ListNode *getMiddle(ListNode *head)
    {
        ListNode *slow = head;
        ListNode *fast = head;
        ListNode *prev = nullptr;

        // Slow moves one step while fast moves two steps.
        while (fast != nullptr && fast->next != nullptr)
        {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        // Break the list into two separate halves.
        if (prev != nullptr)
        {
            prev->next = nullptr;
        }

        // Return the head of the second half.
        return slow;
    }

    // Step 4: Sort Linked List Using Merge Sort
    ListNode *sortList(ListNode *head)
    {
        // Base Case: A list with zero or one node is already sorted.
        if (head == nullptr || head->next == nullptr)
        {
            return head;
        }

        // Find middle and split the list into two halves.
        ListNode *right = getMiddle(head);

        // Recursively sort both halves.
        ListNode *leftSorted = sortList(head);
        ListNode *rightSorted = sortList(right);

        // Merge both sorted halves and return the final sorted list.
        return merge(leftSorted, rightSorted);
    }
};

// Step 5: Print Linked List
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
    // Create the original Linked List.
    ListNode *head = new ListNode(4);
    head->next = new ListNode(2);
    head->next->next = new ListNode(1);
    head->next->next->next = new ListNode(3);

    Solution obj;

    // Print Linked List before sorting.
    cout << "Before sorting: ";
    printList(head);

    // Sort Linked List using Merge Sort.
    head = obj.sortList(head);

    // Print Linked List after sorting.
    cout << "After sorting: ";
    printList(head);

    return 0;
}

/*
DRY RUN:

INPUT:
4 -> 2 -> 1 -> 3 -> NULL


STEP 1: DIVIDE

getMiddle(4)

slow = 4
fast = 4

Iteration 1:
slow = 2
fast = 1

Iteration 2:
slow = 1
fast = NULL

Split:

Left:
4 -> 2

Right:
1 -> 3


STEP 2: DIVIDE LEFT HALF

sortList(4 -> 2)

Split:

Left:
4

Right:
2

Both contain one node.
Base Case executes.

Merge:

4 and 2

Result:
2 -> 4


STEP 3: DIVIDE RIGHT HALF

sortList(1 -> 3)

Split:

Left:
1

Right:
3

Both contain one node.
Base Case executes.

Merge:

1 and 3

Result:
1 -> 3


STEP 4: FINAL MERGE

Left Sorted:
2 -> 4

Right Sorted:
1 -> 3

Compare:

2 vs 1 -> Choose 1
2 vs 3 -> Choose 2
4 vs 3 -> Choose 3
Right list ends -> Attach remaining 4

Final Result:

1 -> 2 -> 3 -> 4 -> NULL


FINAL OUTPUT:

Before sorting: 4 2 1 3
After sorting: 1 2 3 4


COMPLEXITY:

Let n = Number of nodes.

Time Complexity: O(n log n)
There are log n levels of division.
Each level performs O(n) merging work.

Auxiliary Space: O(log n)
Recursive call stack for dividing the list.

KEY CONCEPTS:

1. getMiddle():
   Finds the middle using slow and fast pointers
   and breaks the list into two halves.

2. sortList():
   Recursively sorts both halves.

3. merge():
   Combines two sorted lists into one sorted list.

4. Divide and Conquer:
   Divide -> Sort -> Merge

IMPORTANT:
Merge Sort is suitable for Linked Lists because
it does not require random access or an auxiliary array.
It rearranges existing nodes using pointers.
*/
