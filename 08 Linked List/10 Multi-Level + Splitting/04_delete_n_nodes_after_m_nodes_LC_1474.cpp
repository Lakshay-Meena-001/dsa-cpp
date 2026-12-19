
#include <iostream>
using namespace std;

/*
QUESTION:
Given a Linked List, keep M nodes and delete the next N nodes.
Repeat this process until the Linked List ends.

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9

M = 2
N = 2

OUTPUT:
1 -> 2 -> 5 -> 6 -> 9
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

// Step 2: Delete N Nodes After Every M Nodes
Node *deleteNAfterM(Node *head, int M, int N)
{
    // If the list is empty, return NULL.
    if (head == nullptr)
    {
        return nullptr;
    }

    // If M is 0, no nodes need to be kept.
    if (M == 0)
    {
        return nullptr;
    }

    Node *current = head;

    while (current != nullptr)
    {
        // Step 3: Keep M Nodes
        // Move current to the last node of the current kept block.
        for (int i = 1; i < M && current != nullptr; i++)
        {
            current = current->next;
        }

        // If the list ends before M nodes are reached,
        // no deletion is required.
        if (current == nullptr)
        {
            break;
        }

        // Step 4: Skip N Nodes
        // Save the node immediately after the kept block.
        Node *nextNode = current->next;

        // Move nextNode forward by N nodes.
        for (int i = 1; i <= N && nextNode != nullptr; i++)
        {
            nextNode = nextNode->next;
        }

        // Step 5: Reconnect the List
        // Connect the last kept node to the next remaining node.
        current->next = nextNode;

        // Start the next iteration from the next kept block.
        current = nextNode;
    }

    return head;
}

// Step 6: Print Linked List
void printList(Node *head)
{
    Node *current = head;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

int main()
{
    // Create the original Linked List.
    Node *head = new Node(1);

    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);
    head->next->next->next->next->next = new Node(6);
    head->next->next->next->next->next->next = new Node(7);
    head->next->next->next->next->next->next->next = new Node(8);
    head->next->next->next->next->next->next->next->next = new Node(9);

    int M = 2;
    int N = 2;

    // Print the original Linked List.
    cout << "Original List: ";
    printList(head);

    // Keep M nodes and skip the next N nodes repeatedly.
    head = deleteNAfterM(head, M, N);

    // Print the modified Linked List.
    cout << "After Deletion: ";
    printList(head);

    return 0;
}

/*
DRY RUN:

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9

M = 2
N = 2

STEP 1: Keep First M Nodes

current = 1

Move current M-1 times.

current = 2

Kept:
1 -> 2

STEP 2: Skip Next N Nodes

nextNode = current->next

nextNode = 3

Move nextNode N times.

Iteration 1:
nextNode = 4

Iteration 2:
nextNode = 5

STEP 3: Reconnect

current->next = nextNode

2->next = 5

List:
1 -> 2 -> 5 -> 6 -> 7 -> 8 -> 9

Move current = nextNode = 5.


STEP 4: Keep Next M Nodes

current = 5

Move current to the second node.

current = 6

Kept:
5 -> 6

STEP 5: Skip Next N Nodes

nextNode = 7

Iteration 1:
nextNode = 8

Iteration 2:
nextNode = 9

Reconnect:

6->next = 9

List:
1 -> 2 -> 5 -> 6 -> 9

Move current = 9.


STEP 6: Process Remaining Nodes

current = 9

Only one node remains.

Keep node 9.

No more nodes are available to skip.

current becomes NULL.

LOOP ENDS.


FINAL OUTPUT:

Original List: 1 2 3 4 5 6 7 8 9
After Deletion: 1 2 5 6 9

COMPLEXITY:

Let n = Total number of nodes.

Time Complexity: O(n)
Each node is visited at most once.

Auxiliary Space: O(1)
Only a constant number of pointers and variables are used.

KEY CONCEPTS:

1. M:
   Number of consecutive nodes to keep.

2. N:
   Number of consecutive nodes to skip.

3. nextNode:
   Stores the first node after the current kept block
   and moves forward across the nodes to be skipped.

4. current->next = nextNode:
   Reconnects the kept block with the remaining list.

IMPORTANT:
If M = 0, the function returns NULL.
If N = 0, no nodes are skipped and the original list remains unchanged.
*/
