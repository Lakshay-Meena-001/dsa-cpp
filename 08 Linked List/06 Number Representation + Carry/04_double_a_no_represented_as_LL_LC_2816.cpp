
#include <iostream>
using namespace std;

/*
QUESTION:

Given a Linked List representing a non-negative number.
Each node contains one digit.
Digits are stored in FORWARD ORDER.

Double the number and return the updated Linked List.

INPUT 1:
1 -> 2 -> 9

129 * 2 = 258

OUTPUT 1:
2 -> 5 -> 8 -> NULL


INPUT 2:
9 -> 9 -> 9

999 * 2 = 1998

OUTPUT 2:
1 -> 9 -> 9 -> 8 -> NULL
*/

// Step 1: Create Linked List Node
struct ListNode
{
    int val;
    ListNode *next;

    ListNode(int x)
    {
        val = x;
        next = nullptr;
    }
};

// Step 2: Reverse Linked List
ListNode *reverseList(ListNode *head)
{
    ListNode *prev = nullptr;
    ListNode *curr = head;

    while (curr != nullptr)
    {
        ListNode *nextNode = curr->next;

        curr->next = prev;

        prev = curr;
        curr = nextNode;
    }

    return prev;
}

// Step 3: Double the Number
ListNode *doubleIt(ListNode *head)
{
    // Empty list check
    if (head == nullptr)
    {
        return nullptr;
    }

    // Reverse list to start from rightmost digit
    head = reverseList(head);

    int carry = 0;

    ListNode *curr = head;
    ListNode *prev = nullptr;

    // Multiply each digit by 2
    while (curr != nullptr)
    {
        int sum = curr->val * 2 + carry;

        // Store current digit
        curr->val = sum % 10;

        // Calculate carry
        carry = sum / 10;

        // Move forward
        prev = curr;
        curr = curr->next;
    }

    // If carry remains, create a new node
    if (carry != 0)
    {
        prev->next = new ListNode(carry);
    }

    // Restore original order
    head = reverseList(head);

    return head;
}

// Step 4: Print Linked List
void printList(ListNode *head)
{
    while (head != nullptr)
    {
        cout << head->val;

        if (head->next != nullptr)
            cout << " -> ";

        head = head->next;
    }

    cout << " -> NULL\n";
}

int main()
{
    // INPUT: 129

    ListNode *head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(9);

    cout << "Original: ";
    printList(head);

    // Double the number
    head = doubleIt(head);

    cout << "After doubling: ";
    printList(head);

    return 0;
}

/*
========================================
DRY RUN
========================================

INPUT:

1 -> 2 -> 9

NUMBER = 129

STEP 1: REVERSE LIST

9 -> 2 -> 1


STEP 2: INITIALIZE

carry = 0


ITERATION 1:

curr->val = 9

sum = 9 * 2 + 0
sum = 18

digit = 18 % 10 = 8
carry = 18 / 10 = 1

List = 8 -> 2 -> 1


ITERATION 2:

curr->val = 2

sum = 2 * 2 + 1
sum = 5

digit = 5
carry = 0

List = 8 -> 5 -> 1


ITERATION 3:

curr->val = 1

sum = 1 * 2 + 0
sum = 2

digit = 2
carry = 0

List = 8 -> 5 -> 2


STEP 3: CARRY CHECK

carry = 0

No extra node required.


STEP 4: REVERSE AGAIN

2 -> 5 -> 8


FINAL OUTPUT:

2 -> 5 -> 8 -> NULL


========================================
COMPLEXITY
========================================

Time Complexity: O(n)

Auxiliary Space: O(1)

========================================
KEY FORMULA
========================================

sum = digit * 2 + carry

digit = sum % 10

carry = sum / 10

========================================
*/
