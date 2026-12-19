
#include <iostream>
using namespace std;

/*
QUESTION:
Print all elements of a Singly Linked List in Reverse Order
using Recursion.

INPUT:
10 -> 20 -> 30 -> 40 -> NULL

OUTPUT:
40 30 20 10

EXPLANATION:
Recursion first travels to the last node.
While recursive calls return, we print each node's data.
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

// Step 2: Print Linked List in Reverse Order
void printRecursive(ListNode *head)
{
    // Base Case: Stop recursion when NULL is reached.
    if (head == nullptr)
    {
        return;
    }

    // Step 3: First reach the last node through recursive calls.
    printRecursive(head->next);

    // Step 4: Print the current node while recursion returns.
    cout << head->data << " ";
}

int main()
{
    // Create First Node
    ListNode *head = new ListNode(10);

    // Connect remaining nodes
    head->next = new ListNode(20);
    head->next->next = new ListNode(30);
    head->next->next->next = new ListNode(40);

    // Call recursive function to print in reverse order
    cout << "Reverse Linked List: ";
    printRecursive(head);

    cout << endl;

    return 0;
}

/*
DRY RUN:

INPUT:
10 -> 20 -> 30 -> 40 -> NULL

RECURSIVE CALLS (GOING DOWN):

printRecursive(10)
    |
printRecursive(20)
    |
printRecursive(30)
    |
printRecursive(40)
    |
printRecursive(NULL)

Base Case Executes.
Now recursion starts returning.


STACK UNWINDING (COMING BACK):

Call for node 40 returns:
Print 40

Call for node 30 returns:
Print 30

Call for node 20 returns:
Print 20

Call for node 10 returns:
Print 10


OUTPUT:
40 30 20 10


COMPLEXITY:

Time Complexity: O(n)
Every node is visited exactly once.

Auxiliary Space: O(n)
Recursive calls occupy the call stack.

KEY CONCEPT:

Recursive Call -> Print

First reach the last node, then process nodes
while recursive calls return.

This is called Post-recursion processing.
*/
