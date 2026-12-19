
#include <iostream>
using namespace std;

/*
QUESTION:
Given two Linked Lists representing two non-negative numbers.
Digits are stored in REVERSE ORDER.

Add both numbers and return the sum as a Linked List.
The answer must also be stored in REVERSE ORDER.

INPUT:
l1 = 2 -> 4 -> 3
l2 = 5 -> 6 -> 4

Numbers:
342 + 465 = 807

OUTPUT:
7 -> 0 -> 8 -> NULL

EXPLANATION:
Input Linked Lists are in reverse order.
Therefore, output Linked List will also be in reverse order.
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


// Step 2: Add Two Numbers
ListNode *addTwoNumbers(ListNode *l1, ListNode *l2)
{
    // Dummy node: Starting point of result Linked List
    ListNode dummy(0);

    // Tail always points to the last node of result
    ListNode *tail = &dummy;

    // Initially carry is zero
    int carry = 0;


    // Step 3: Loop runs until both lists and carry are finished
    while (l1 != nullptr || l2 != nullptr || carry != 0)
    {
        // Step 4: Get values from both Linked Lists
        // If any list ends, take its value as 0

        int x = (l1 != nullptr) ? l1->data : 0;
        int y = (l2 != nullptr) ? l2->data : 0;


        // Step 5: Add both digits and previous carry
        int sum = x + y + carry;


        // Step 6: Extract digit and calculate new carry

        int digit = sum % 10;
        carry = sum / 10;


        // Step 7: Create a new node with result digit
        tail->next = new ListNode(digit);


        // Move tail to the newly created node
        tail = tail->next;


        // Step 8: Move both Linked Lists forward

        if (l1 != nullptr)
        {
            l1 = l1->next;
        }

        if (l2 != nullptr)
        {
            l2 = l2->next;
        }
    }


    // Step 9: Return actual result
    // Skip dummy node because it is only a temporary node

    return dummy.next;
}


// Step 10: Print Linked List
void printList(ListNode *head)
{
    while (head != nullptr)
    {
        cout << head->data;

        if (head->next != nullptr)
            cout << " -> ";

        head = head->next;
    }

    cout << " -> NULL\n";
}


int main()
{
    // Create First Linked List
    // Represents number 342

    ListNode *l1 = new ListNode(2);
    l1->next = new ListNode(4);
    l1->next->next = new ListNode(3);


    // Create Second Linked List
    // Represents number 465

    ListNode *l2 = new ListNode(5);
    l2->next = new ListNode(6);
    l2->next->next = new ListNode(4);


    // Call function to add both numbers

    ListNode *result = addTwoNumbers(l1, l2);


    // Print final result

    cout << "Input 1: ";
    printList(l1);

    cout << "Input 2: ";
    printList(l2);

    cout << "Output: ";
    printList(result);


    return 0;
}


/*
========================================
DRY RUN
========================================

INPUT:

l1 = 2 -> 4 -> 3
l2 = 5 -> 6 -> 4

Initially:
carry = 0
result = Empty


ITERATION 1:

x = 2
y = 5
carry = 0

sum = 2 + 5 + 0 = 7

digit = 7 % 10 = 7
carry = 7 / 10 = 0

Create new node 7

result = 7


ITERATION 2:

x = 4
y = 6
carry = 0

sum = 4 + 6 + 0 = 10

digit = 10 % 10 = 0
carry = 10 / 10 = 1

Create new node 0

result = 7 -> 0


ITERATION 3:

x = 3
y = 4
carry = 1

sum = 3 + 4 + 1 = 8

digit = 8 % 10 = 8
carry = 8 / 10 = 0

Create new node 8

result = 7 -> 0 -> 8


LOOP ENDS:

l1 = NULL
l2 = NULL
carry = 0

All conditions are false.


FINAL OUTPUT:

7 -> 0 -> 8 -> NULL


========================================
COMPLEXITY
========================================

Time Complexity:
O(max(n, m))

Space Complexity:
O(max(n, m)) for result Linked List.

Auxiliary Space:
O(1)

========================================
KEY FORMULA
========================================

sum = x + y + carry

digit = sum % 10

carry = sum / 10

========================================
*/
