
#include <iostream>
using namespace std;

/*
QUESTION:
Flatten a Linked List where every node has two pointers:
next and bottom.

The next pointer connects different linked lists.
The bottom pointer connects nodes within a sorted linked list.

Merge all linked lists into one sorted linked list
using the bottom pointer.

INPUT:

5 -> 10 -> 19 -> 28
|    |     |     |
7    20    22    35
|          |     |
8          50    40
|                |
30               45

OUTPUT:
5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50
*/

// Step 1: Create Linked List Node
struct Node
{
    int data;
    Node *next;
    Node *bottom;

    Node(int value)
    {
        data = value;
        next = nullptr;
        bottom = nullptr;
    }
};

// Step 2: Merge Two Sorted Linked Lists Using Bottom Pointer
Node *merge(Node *list1, Node *list2)
{
    // If first list is empty, return second list.
    if (list1 == nullptr)
    {
        return list2;
    }

    // If second list is empty, return first list.
    if (list2 == nullptr)
    {
        return list1;
    }

    // Choose the smaller node and recursively merge the remaining lists.
    if (list1->data <= list2->data)
    {
        list1->bottom = merge(list1->bottom, list2);
        return list1;
    }
    else
    {
        list2->bottom = merge(list1, list2->bottom);
        return list2;
    }
}

// Step 3: Flatten the Entire Linked List
Node *flatten(Node *head)
{
    // Base Case: If the list is empty or contains only one list,
    // no further flattening is required.
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    // Recursively flatten all remaining linked lists.
    Node *remainingList = flatten(head->next);

    // Merge the current list with the already flattened remaining lists.
    head = merge(head, remainingList);

    return head;
}

// Step 4: Print Flattened Linked List Using Bottom Pointer
void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " ";
        head = head->bottom;
    }

    cout << endl;
}

int main()
{
    // Create First Linked List
    Node *head = new Node(5);
    head->bottom = new Node(7);
    head->bottom->bottom = new Node(8);
    head->bottom->bottom->bottom = new Node(30);

    // Create Second Linked List
    head->next = new Node(10);
    head->next->bottom = new Node(20);

    // Create Third Linked List
    head->next->next = new Node(19);
    head->next->next->bottom = new Node(22);
    head->next->next->bottom->bottom = new Node(50);

    // Create Fourth Linked List
    head->next->next->next = new Node(28);
    head->next->next->next->bottom = new Node(35);
    head->next->next->next->bottom->bottom = new Node(40);
    head->next->next->next->bottom->bottom->bottom = new Node(45);

    // Flatten all linked lists into one sorted list.
    head = flatten(head);

    // Print the final flattened Linked List.
    cout << "Flattened List: ";
    printList(head);

    return 0;
}

/*
DRY RUN:

Initially:

List 1: 5 -> 7 -> 8 -> 30
List 2: 10 -> 20
List 3: 19 -> 22 -> 50
List 4: 28 -> 35 -> 40 -> 45


STEP 1: Recursive Flattening

flatten(5)
    |
flatten(10)
    |
flatten(19)
    |
flatten(28)
    |
flatten(NULL)

Now recursion starts returning.


STEP 2: Merge List 4

28 -> 35 -> 40 -> 45

Only one list remains, so return it.


STEP 3: Merge List 3 and List 4

19 -> 22 -> 50
28 -> 35 -> 40 -> 45

Merged:
19 -> 22 -> 28 -> 35 -> 40 -> 45 -> 50


STEP 4: Merge List 2 and Remaining List

10 -> 20
19 -> 22 -> 28 -> 35 -> 40 -> 45 -> 50

Merged:
10 -> 19 -> 20 -> 22 -> 28 -> 35 -> 40 -> 45 -> 50


STEP 5: Merge List 1 and Remaining List

5 -> 7 -> 8 -> 30
10 -> 19 -> 20 -> 22 -> 28 -> 35 -> 40 -> 45 -> 50

Final Merged List:

5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22
   -> 28 -> 30 -> 35 -> 40 -> 45 -> 50


COMPLEXITY:

Let N = Total number of nodes across all lists.

Time Complexity: O(N * K)
K = Number of linked lists.

Each merge processes the nodes of the lists being merged.
Across K lists, each node can participate in up to K merges.

Auxiliary Space: O(K + N)
Recursive calls of flatten() and merge() occupy the call stack.
The worst-case recursion depth can be O(N).

KEY CONCEPTS:

1. next pointer:
   Connects different linked lists.

2. bottom pointer:
   Connects nodes within each sorted linked list.

3. flatten():
   Recursively flattens the remaining lists.

4. merge():
   Merges two sorted lists using the bottom pointer.

IMPORTANT:
All individual linked lists must be sorted.
The final flattened list uses bottom pointers.
*/
