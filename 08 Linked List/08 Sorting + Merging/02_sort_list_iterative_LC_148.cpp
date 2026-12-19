
#include <iostream>
using namespace std;

/*
QUESTION:
Sort a Singly Linked List using Iterative Bottom-Up Merge Sort.

INPUT:
4 -> 2 -> 1 -> 3 -> NULL

OUTPUT:
1 -> 2 -> 3 -> 4 -> NULL

EXPLANATION:
Instead of recursion, we sort the Linked List iteratively.

1. Calculate the total number of nodes.
2. Start by merging groups of size 1.
3. Increase group size: 1, 2, 4, 8...
4. Split the list into two groups.
5. Merge both sorted groups.
6. Repeat until the entire Linked List is sorted.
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
    // Step 2: Merge Two Sorted Linked Lists
    Node *merge(Node *left, Node *right)
    {
        // Dummy node provides the starting point of the merged list.
        Node* dummy = new Node(0);
        Node *tail = dummy;

        // Compare nodes and attach the smaller node.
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

        // Attach the remaining nodes.
        if (left != nullptr)
        {
            tail->next = left;
        }

        if (right != nullptr)
        {
            tail->next = right;
        }

        // Return the merged list.
        return dummy->next;
    }

    // Step 3: Split the List After the Given Number of Nodes
    // Return the remaining list and disconnect the first part.
    Node *split(Node *head, int size)
    {
        Node *current = head;

        // Move to the last node of the first group.
        for (int i = 1; current != nullptr && i < size; i++)
        {
            current = current->next;
        }

        // No nodes are available.
        if (current == nullptr)
        {
            return nullptr;
        }

        // Store the beginning of the remaining list.
        Node *remainingList = current->next;

        // Disconnect the first group from the remaining list.
        current->next = nullptr;

        return remainingList;
    }

    // Step 4: Sort Linked List Using Iterative Bottom-Up Merge Sort
    Node *sortList(Node *head)
    {
        // Base Case: Empty or single-node list is already sorted.
        if (head == nullptr || head->next == nullptr)
        {
            return head;
        }

        // Step 5: Calculate Total Number of Nodes
        int length = 0;
        Node *current = head;

        while (current != nullptr)
        {
            length++;
            current = current->next;
        }

        // Dummy node maintains the starting point of the list.
        Node* dummy = new Node(0);
        dummy->next = head;

        // Step 6: Increase the Group Size After Every Pass.
        for (int size = 1; size < length; size *= 2)
        {
            Node *current = dummy->next;
            Node *tail = dummy;

            // Process the entire Linked List in groups.
            while (current != nullptr)
            {
                // First sorted group.
                Node *left = current;

                // Split and get the second group.
                Node *right = split(left, size);

                // Split the second group and save the remaining list.
                current = split(right, size);

                // Merge both sorted groups.
                Node *merged = merge(left, right);

                // Attach merged groups to the sorted portion.
                tail->next = merged;

                // Move tail to the end of the merged group.
                while (tail->next != nullptr)
                {
                    tail = tail->next;
                }
            }
        }

        // Return the head of the completely sorted Linked List.
        return dummy->next;
    }
};

// Step 7: Print Linked List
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

    // Sort Linked List using Iterative Merge Sort.
    head = obj.sortList(head);

    // Print Linked List after sorting.
    cout << "After sorting: ";
    printList(head);

    return 0;
}

/*
DRY RUN:

INPUT:
4 -> 2 -> 1 -> 3

length = 4

PASS 1: size = 1

Divide into groups of 1:

Left:  4
Right: 2

Merge:
2 -> 4

Next groups:

Left:  1
Right: 3

Merge:
1 -> 3

After Pass 1:

2 -> 4 -> 1 -> 3


PASS 2: size = 2

Divide into groups of 2:

Left:  2 -> 4
Right: 1 -> 3

Merge:

Compare 2 and 1 -> Choose 1
Compare 2 and 3 -> Choose 2
Compare 4 and 3 -> Choose 3
Right list ends -> Attach 4

After Pass 2:

1 -> 2 -> 3 -> 4


LOOP ENDS:

Next size = 4

size < length becomes false.

The Linked List is sorted.


FINAL OUTPUT:

Before sorting: 4 2 1 3
After sorting: 1 2 3 4


COMPLEXITY:

Let n = Number of nodes.

Time Complexity: O(n log n)
There are log n passes.
Each pass processes all n nodes.

Auxiliary Space: O(1)
No recursion or additional data structures are used.
Only a constant number of pointers are maintained.

KEY CONCEPTS:

1. merge():
   Merges two sorted groups.

2. split():
   Separates a group of the given size.

3. size *= 2:
   Doubles the group size after every pass.

4. dummy:
   Maintains the starting point of the sorted list.

5. tail:
   Tracks the end of the already merged portion.

IMPORTANT:
Recursive Merge Sort uses the call stack.
Iterative Bottom-Up Merge Sort avoids recursion.

Both have O(n log n) time complexity.
*/
