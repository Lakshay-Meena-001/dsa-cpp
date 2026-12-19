
#include <iostream>
using namespace std;

/*
QUESTION:
Print all elements of a Singly Linked List using Recursion.

INPUT:
10 -> 20 -> 30 -> 40 -> NULL

OUTPUT:
10 20 30 40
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

// Step 2: Print Linked List Using Recursion
void printRecursive(ListNode *head)
{
    // Base Case: Stop recursion when the end of Linked List is reached.
    if (head == nullptr)
    {
        return;
    }

    // Print the current node before making the recursive call.
    cout << head->data << " ";

    // Move to the next node through recursion.
    printRecursive(head->next);
}

int main()
{
    // Create First Node
    ListNode *head = new ListNode(10);

    // Connect remaining nodes
    head->next = new ListNode(20);
    head->next->next = new ListNode(30);
    head->next->next->next = new ListNode(40);

    // Call recursive function to print the Linked List
    cout << "Linked List: ";
    printRecursive(head);

    cout << endl;

    return 0;
}

/*
DRY RUN:

Input:
10 -> 20 -> 30 -> 40 -> NULL

Call 1: head = 10
Print 10
Call printRecursive(20)

Call 2: head = 20
Print 20
Call printRecursive(30)

Call 3: head = 30
Print 30
Call printRecursive(40)

Call 4: head = 40
Print 40
Call printRecursive(NULL)

Call 5: head = NULL
Base Case executes.
Return from recursion.

OUTPUT:
10 20 30 40


COMPLEXITY:

Time Complexity: O(n)
Every node is visited exactly once.

Auxiliary Space: O(n)
Recursive calls occupy the call stack.

KEY CONCEPT:
Print before recursive call = Forward Order.
Print after recursive call = Reverse Order.
*/
