
#include <iostream>
using namespace std;

/*
QUESTION:
Sort a Singly Linked List using Insertion Sort.

INPUT:
4 -> 2 -> 1 -> 3 -> NULL

OUTPUT:
1 -> 2 -> 3 -> 4 -> NULL

EXPLANATION:
Insertion Sort builds a sorted Linked List one node at a time.

1. Take the current node.
2. Find its correct position in the sorted portion.
3. Insert the current node at that position.
4. Repeat until all nodes are processed.
*/

// Step 1: Create Linked List Node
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

class Solution
{
public:
    // Step 2: Sort Linked List Using Insertion Sort
    Node *insertionSortList(Node *head)
    {
        // Dummy node provides the starting point of the sorted list.
        Node *dummy = new Node(0);

        // Current node points to the first node of the original list.
        Node *curr = head;

        // Process every node of the original Linked List.
        while (curr != nullptr)
        {
            // Store the next node before changing current node's link.
            Node *nextNode = curr->next;

            // Start searching from the beginning of the sorted list.
            Node *prev = dummy;

            // Find the correct insertion position for current node.
            // <= keeps equal elements in their original relative order.
            while (prev->next != nullptr && prev->next->data <= curr->data)
            {
                prev = prev->next;
            }

            // Connect current node to the next node of its position.
            curr->next = prev->next;

            // Insert current node after prev.
            prev->next = curr;

            // Move to the next node of the original list.
            curr = nextNode;
        }

        // Return the sorted list, skipping the dummy node.
        return dummy->next;
    }
};

// Step 3: Print Linked List
void printList(Node *head)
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
    Node *head = new Node(4);
    head->next = new Node(2);
    head->next->next = new Node(1);
    head->next->next->next = new Node(3);

    Solution obj;

    // Print Linked List before sorting.
    cout << "Before sorting: ";
    printList(head);

    // Sort Linked List using Insertion Sort.
    head = obj.insertionSortList(head);

    // Print Linked List after sorting.
    cout << "After sorting: ";
    printList(head);

    return 0;
}

/*
DRY RUN:

INPUT:
4 -> 2 -> 1 -> 3 -> NULL

Initially:
Sorted List = Empty


ITERATION 1:

curr = 4

No node exists in sorted list.

Insert 4.

Sorted List:
4


ITERATION 2:

curr = 2

Compare 2 with 4.

2 < 4

Insert 2 before 4.

Sorted List:
2 -> 4


ITERATION 3:

curr = 1

Compare 1 with 2.

1 < 2

Insert 1 before 2.

Sorted List:
1 -> 2 -> 4


ITERATION 4:

curr = 3

Compare 3 with 1.
Move prev to 1.

Compare 3 with 2.
Move prev to 2.

Compare 3 with 4.
Stop.

Insert 3 between 2 and 4.

Sorted List:
1 -> 2 -> 3 -> 4


LOOP ENDS:

curr = NULL

All nodes have been processed.


FINAL OUTPUT:

Before sorting: 4 2 1 3
After sorting: 1 2 3 4


COMPLEXITY:

Let n = Number of nodes.

Best Time Complexity: O(n)
When the Linked List is already sorted.

Average Time Complexity: O(n²)

Worst Time Complexity: O(n²)
When the Linked List is in reverse order.

Auxiliary Space: O(1)
Only a constant number of pointers are used.

KEY CONCEPTS:

1. Dummy:
   Starting point of the sorted Linked List.

2. curr:
   Node currently being inserted.

3. nextNode:
   Stores the next node of the original list.

4. prev:
   Finds the correct insertion position.

5. curr->next = prev->next:
   Connects current node to the next node.

6. prev->next = curr:
   Inserts current node at the correct position.

IMPORTANT:
Always save nextNode before changing curr->next.
Otherwise, the remaining original list may become inaccessible.
*/
