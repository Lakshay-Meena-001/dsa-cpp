
#include <iostream>
using namespace std;

/*
QUESTION:

Given a Linked List representing a non-negative number.
Each node contains one digit.
Digits are stored in FORWARD ORDER.

Add 1 to the number and return the updated Linked List.

INPUT 1:
1 -> 2 -> 9

129 + 1 = 130

OUTPUT 1:
1 -> 3 -> 0 -> NULL


INPUT 2:
9 -> 9 -> 9

999 + 1 = 1000

OUTPUT 2:
1 -> 0 -> 0 -> 0 -> NULL


APPROACHES:
1. Reverse -> Add One -> Reverse Back
2. Recursion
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
        ListNode *next = curr->next;

        curr->next = prev;

        prev = curr;
        curr = next;
    }

    return prev;
}

// APPROACH 1: Reverse -> Add One -> Reverse Back
ListNode *addOneReverse(ListNode *head)
{
    // Reverse list to start from rightmost digit
    head = reverseList(head);

    ListNode *curr = head;
    int carry = 1;

    // Add 1 and propagate carry
    while (curr != nullptr && carry != 0)
    {
        int sum = curr->val + carry;

        curr->val = sum % 10;
        carry = sum / 10;

        // If carry remains at last node, create new node
        if (carry != 0 && curr->next == nullptr)
        {
            curr->next = new ListNode(0);
        }

        curr = curr->next;
    }

    // Restore original order
    head = reverseList(head);

    return head;
}

// APPROACH 2: Recursive Helper
int addOneHelper(ListNode *node)
{
    // Base case: return carry 1
    if (node == nullptr)
    {
        return 1;
    }

    // Process next node first
    int carry = addOneHelper(node->next);

    // Add carry to current digit
    int sum = node->val + carry;

    node->val = sum % 10;

    return sum / 10;
}

// Recursive Approach
ListNode *addOneRecursive(ListNode *head)
{
    int carry = addOneHelper(head);

    // If final carry remains, create new head
    if (carry != 0)
    {
        ListNode *newHead = new ListNode(carry);

        newHead->next = head;
        head = newHead;
    }

    return head;
}

// Step 3: Print Linked List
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
    // INPUT 1: 129

    ListNode *head1 = new ListNode(1);
    head1->next = new ListNode(2);
    head1->next->next = new ListNode(9);

    cout << "Original: ";
    printList(head1);

    // Using Reverse Approach
    ListNode *result1 = addOneReverse(head1);

    cout << "Reverse Approach: ";
    printList(result1);

    // INPUT 2: 999

    ListNode *head2 = new ListNode(9);
    head2->next = new ListNode(9);
    head2->next->next = new ListNode(9);

    cout << "\nOriginal: ";
    printList(head2);

    // Using Recursive Approach
    ListNode *result2 = addOneRecursive(head2);

    cout << "Recursive Approach: ";
    printList(result2);

    return 0;
}

/*
========================================
DRY RUN: APPROACH 1 (REVERSE)
========================================

INPUT:
1 -> 2 -> 9

STEP 1: Reverse Linked List

9 -> 2 -> 1

STEP 2: carry = 1

ITERATION 1:

curr->val = 9
carry = 1

sum = 9 + 1 = 10

digit = 10 % 10 = 0
carry = 10 / 10 = 1

List = 0 -> 2 -> 1


ITERATION 2:

curr->val = 2
carry = 1

sum = 2 + 1 = 3

digit = 3
carry = 0

List = 0 -> 3 -> 1


STEP 3: Reverse Again

1 -> 3 -> 0

OUTPUT:
1 -> 3 -> 0 -> NULL


========================================
DRY RUN: APPROACH 2 (RECURSION)
========================================

INPUT:
9 -> 9 -> 9

STEP 1: Recursion goes to NULL

9 -> 9 -> 9 -> NULL

STEP 2: Return starts

BASE CASE:
NULL returns carry = 1


LAST NODE:

9 + 1 = 10

digit = 0
carry = 1


SECOND NODE:

9 + 1 = 10

digit = 0
carry = 1


FIRST NODE:

9 + 1 = 10

digit = 0
carry = 1


STEP 3: Final carry remains 1

Create new head with value 1.

OUTPUT:

1 -> 0 -> 0 -> 0 -> NULL


========================================
COMPLEXITY
========================================

REVERSE APPROACH:

Time Complexity: O(n)
Auxiliary Space: O(1)


RECURSIVE APPROACH:

Time Complexity: O(n)
Auxiliary Space: O(n)
(Recursion call stack)


KEY LOGIC:

sum = digit + carry

digit = sum % 10

carry = sum / 10

========================================
*/
