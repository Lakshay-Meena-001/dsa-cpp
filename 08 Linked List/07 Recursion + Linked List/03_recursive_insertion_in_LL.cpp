
#include <iostream>
using namespace std;

/*
QUESTION:
Insert a new node at a given position in a Singly Linked List
using Recursion.

INPUT:
10 -> 20 -> 30 -> 40 -> NULL

Position = 2
Value = 25

OUTPUT:
10 -> 20 -> 25 -> 30 -> 40 -> NULL

EXPLANATION:
We use recursion to reach the required position.

When pos becomes 0:
1. Create a new node.
2. Connect the new node to the current node.
3. Return the new node.

While recursion returns, update the next pointers
to reconnect the Linked List.

NOTE:
Linked List indexing starts from 0.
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


// Step 2: Insert Node at Given Position Using Recursion
ListNode *insertRecursive(ListNode *current, int pos, int value)
{
    // Step 3: Base Case
    // When pos becomes 0, we have reached the insertion position.
    if (pos == 0)
    {
        // Create a new node with the given value.
        ListNode *newNode = new ListNode(value);

        // Connect the new node to the current node.
        newNode->next = current;

        // Return the new node to connect it with the previous node.
        return newNode;
    }

    // Step 4: Handle Invalid Position
    // If current becomes NULL before reaching the position,
    // the insertion position is outside the Linked List.
    if (current == nullptr)
    {
        return current;
    }

    // Step 5: Recursive Call
    // Move to the next node and decrease the position by 1.
    // While recursion returns, update next pointers.
    current->next = insertRecursive(current->next, pos - 1, value);

    // Return the current node to maintain the original connection.
    return current;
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
    // Create the original Linked List
    ListNode *head = new ListNode(10);
    head->next = new ListNode(20);
    head->next->next = new ListNode(30);
    head->next->next->next = new ListNode(40);

    // Print Linked List before insertion
    cout << "Before: ";
    printList(head);

    // Insert 25 at index 2
    // Update head because insertion at position 0 can change the head.
    head = insertRecursive(head, 2, 25);

    // Print Linked List after insertion
    cout << "After: ";
    printList(head);

    return 0;
}


/*
DRY RUN:

INPUT:
10 -> 20 -> 30 -> 40 -> NULL

pos = 2
value = 25

Initially:
current = 10


RECURSIVE CALLS (GOING DOWN):

Call 1:
current = 10, pos = 2

pos != 0
Move to next node.

insertRecursive(20, 1, 25)


Call 2:
current = 20, pos = 1

pos != 0
Move to next node.

insertRecursive(30, 0, 25)


Call 3:
current = 30, pos = 0

Base Case Executes.

Create new node 25.

newNode->next = current

25 -> 30

Return newNode (25).


RECURSION RETURNS (STACK UNWINDING):

Call 2:
current = 20

current->next = 25

Linked List:
20 -> 25 -> 30 -> 40

Return 20.


Call 1:
current = 10

current->next = 20

Linked List:
10 -> 20 -> 25 -> 30 -> 40

Return 10.


FINAL OUTPUT:

Before: 10 20 30 40
After: 10 20 25 30 40


COMPLEXITY:

Time Complexity: O(n)
In the worst case, recursion traverses the entire Linked List.

Auxiliary Space: O(n)
Recursive calls occupy the call stack.

KEY CONCEPT:

current->next = insertRecursive(current->next, pos - 1, value);

This statement reconnects the Linked List
while recursive calls return.

IMPORTANT:
Always assign the returned pointer to head:

head = insertRecursive(head, pos, value);

Because insertion at position 0 changes the head.
*/
