
#include <iostream>
#include <vector>
using namespace std;

/*
QUESTION:
Merge K sorted Linked Lists into one sorted Linked List.

INPUT:
lists = [
    1 -> 4 -> 5,
    1 -> 3 -> 4,
    2 -> 6
]

OUTPUT:
1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6

EXPLANATION:
1. Start with an empty result list.
2. Merge the result list with each input list.
3. Store the merged result for the next iteration.
4. Return the final sorted Linked List.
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
    ListNode *mergeTwoLists(ListNode *list1, ListNode *list2)
    {
        // Dummy node provides the starting point of the merged list.
        ListNode*  dummy = new ListNode(0);
        ListNode *tail = dummy;

        // Compare nodes and attach the smaller node.
        while (list1 != nullptr && list2 != nullptr)
        {
            if (list1->data <= list2->data)
            {
                tail->next = list1;
                list1 = list1->next;
            }
            else
            {
                tail->next = list2;
                list2 = list2->next;
            }

            // Move tail to the newly attached node.
            tail = tail->next;
        }

        // Attach the remaining nodes.
        if (list1 != nullptr)
        {
            tail->next = list1;
        }

        if (list2 != nullptr)
        {
            tail->next = list2;
        }

        // Return the actual head, skipping the dummy node.
        return dummy->next;
    }

    // Step 3: Merge K Sorted Linked Lists
    ListNode *mergeKLists(vector<ListNode *> &lists)
    {
        // Initially, the result list is empty.
        ListNode *result = nullptr;

        // Merge each list with the previously merged result.
        for (ListNode *list : lists)
        {
            result = mergeTwoLists(result, list);
        }

        // Return the final merged Linked List.
        return result;
    }
};

// Step 4: Print Linked List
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
    list1->next = new ListNode(4);
    list1->next->next = new ListNode(5);

    // Create Second Sorted Linked List
    ListNode *list2 = new ListNode(1);
    list2->next = new ListNode(3);
    list2->next->next = new ListNode(4);

    // Create Third Sorted Linked List
    ListNode *list3 = new ListNode(2);
    list3->next = new ListNode(6);

    // Store all Linked Lists in a vector.
    vector<ListNode *> lists = {list1, list2, list3};

    Solution obj;

    // Merge all K sorted Linked Lists.
    ListNode *result = obj.mergeKLists(lists);

    // Print the final merged Linked List.
    cout << "Merged List: ";
    printList(result);

    return 0;
}

/*
DRY RUN:

INPUT:

List 1: 1 -> 4 -> 5
List 2: 1 -> 3 -> 4
List 3: 2 -> 6

Initially:
result = NULL


ITERATION 1:

Merge result with List 1.

NULL + 1 -> 4 -> 5

result:
1 -> 4 -> 5


ITERATION 2:

Merge result with List 2.

1 -> 4 -> 5
1 -> 3 -> 4

Compare and merge:

1 vs 1 -> Choose 1
4 vs 1 -> Choose 1
4 vs 3 -> Choose 3
4 vs 4 -> Choose 4
5 vs 4 -> Choose 4
Attach remaining 5

result:
1 -> 1 -> 3 -> 4 -> 4 -> 5


ITERATION 3:

Merge result with List 3.

1 -> 1 -> 3 -> 4 -> 4 -> 5
2 -> 6

Compare and merge:

1 vs 2 -> Choose 1
1 vs 2 -> Choose 1
3 vs 2 -> Choose 2
3 vs 6 -> Choose 3
4 vs 6 -> Choose 4
4 vs 6 -> Choose 4
5 vs 6 -> Choose 5
Attach remaining 6

result:
1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6


FINAL OUTPUT:

1 1 2 3 4 4 5 6


COMPLEXITY:

Let:
K = Number of Linked Lists
N = Total Number of Nodes

Time Complexity: O(N * K)
Each list is merged sequentially with the
previously merged result.

Auxiliary Space: O(1)
Only a constant number of pointers are used.
No additional nodes or recursion are required.

KEY CONCEPTS:

1. mergeTwoLists():
   Merges two sorted Linked Lists.

2. mergeKLists():
   Repeatedly merges each list with the result.

3. result:
   Stores the merged Linked List after every iteration.

IMPORTANT:
Every input Linked List must be sorted.

This is sequential merging, not divide-and-conquer merging.
*/
