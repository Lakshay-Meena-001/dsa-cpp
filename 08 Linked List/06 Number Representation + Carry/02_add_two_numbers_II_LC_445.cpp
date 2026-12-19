
#include <iostream>
#include <stack>
using namespace std;

/*
QUESTION:
Given two Linked Lists representing two numbers.
Digits are stored in FORWARD ORDER.

Add both numbers and return the result in FORWARD ORDER.

INPUT:
l1 = 7 -> 2 -> 4 -> 3
l2 = 5 -> 6 -> 4

NUMBERS:
7243 + 564 = 7807

OUTPUT:
7 -> 8 -> 0 -> 7 -> NULL

APPROACHES:
1. Reverse Linked List Method
2. Stack Method
*/

// Step 1: Linked List Node
struct ListNode
{
    int val;
    ListNode *next;

    ListNode(int value)
    {
        val = value;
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
        // Save next node
        ListNode *next = curr->next;

        // Reverse current link
        curr->next = prev;

        // Move pointers
        prev = curr;
        curr = next;
    }

    return prev;
}

// APPROACH 1: Reverse Linked List Method
ListNode *addTwoNumbersReverse(ListNode *l1, ListNode *l2)
{
    // Reverse both input lists
    l1 = reverseList(l1);
    l2 = reverseList(l2);

    // Dummy node and tail
    ListNode *dummy = new ListNode(0);
    ListNode *temp = dummy;

    int carry = 0;

    // Add digits
    while (l1 != nullptr || l2 != nullptr || carry != 0)
    {
        int x = (l1 != nullptr) ? l1->val : 0;
        int y = (l2 != nullptr) ? l2->val : 0;

        int sum = x + y + carry;

        int digit = sum % 10;
        carry = sum / 10;

        // Insert at end
        temp->next = new ListNode(digit);
        temp = temp->next;

        if (l1 != nullptr)
        {
            l1 = l1->next;
        }

        if (l2 != nullptr)
        {
            l2 = l2->next;
        }
    }

    // Reverse result to forward order
    ListNode *result = reverseList(dummy->next);

    delete dummy;

    return result;
}

// APPROACH 2: Stack Method
ListNode *addTwoNumbers(ListNode *l1, ListNode *l2)
{
    stack<int> s1;
    stack<int> s2;

    // Step 1: Push first list digits into stack
    while (l1 != nullptr)
    {
        s1.push(l1->val);
        l1 = l1->next;
    }

    // Step 2: Push second list digits into stack
    while (l2 != nullptr)
    {
        s2.push(l2->val);
        l2 = l2->next;
    }

    int carry = 0;

    // Initially result is empty
    ListNode *result = nullptr;

    // Step 3: Add digits from stack
    while (!s1.empty() || !s2.empty() || carry != 0)
    {
        int x = 0;
        int y = 0;

        // Get top value from first stack
        if (!s1.empty())
        {
            x = s1.top();
            s1.pop();
        }

        // Get top value from second stack
        if (!s2.empty())
        {
            y = s2.top();
            s2.pop();
        }

        // Addition
        int sum = x + y + carry;

        int digit = sum % 10;
        carry = sum / 10;

        // Step 4: Insert new node at FRONT
        ListNode *newNode = new ListNode(digit);

        newNode->next = result;
        result = newNode;
    }

    return result;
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
    // First Linked List: 7243
    ListNode *l1 = new ListNode(7);
    l1->next = new ListNode(2);
    l1->next->next = new ListNode(4);
    l1->next->next->next = new ListNode(3);

    // Second Linked List: 564
    ListNode *l2 = new ListNode(5);
    l2->next = new ListNode(6);
    l2->next->next = new ListNode(4);

    // Call Stack Method
    ListNode *result = addTwoNumbers(l1, l2);

    // To use Reverse Method instead, call:
    // ListNode *result = addTwoNumbersReverse(l1, l2);

    cout << "Input 1: ";
    printList(l1);

    cout << "Input 2: ";
    printList(l2);

    cout << "Output: ";
    printList(result);

    return 0;
}

/*
====================================
DRY RUN: STACK METHOD
====================================

INPUT:

l1 = 7 -> 2 -> 4 -> 3
l2 = 5 -> 6 -> 4

Numbers:
7243 + 564 = 7807


STEP 1: PUSH INTO STACK

s1 (top to bottom):
3, 4, 2, 7

s2 (top to bottom):
4, 6, 5


STEP 2: ADDITION

ITERATION 1:

x = 3
y = 4
carry = 0

sum = 3 + 4 + 0 = 7

digit = 7
carry = 0

Insert 7 at front.

result = 7


ITERATION 2:

x = 4
y = 6
carry = 0

sum = 4 + 6 + 0 = 10

digit = 0
carry = 1

Insert 0 at front.

result = 0 -> 7


ITERATION 3:

x = 2
y = 5
carry = 1

sum = 2 + 5 + 1 = 8

digit = 8
carry = 0

Insert 8 at front.

result = 8 -> 0 -> 7


ITERATION 4:

x = 7
y = 0 (second stack empty)
carry = 0

sum = 7 + 0 + 0 = 7

digit = 7
carry = 0

Insert 7 at front.

result = 7 -> 8 -> 0 -> 7


FINAL OUTPUT:

7 -> 8 -> 0 -> 7 -> NULL


====================================
COMPLEXITY
====================================

STACK METHOD:

Time Complexity: O(n + m)

Space Complexity: O(n + m)
(For two stacks and result Linked List)


REVERSE METHOD:

Time Complexity: O(n + m)

Auxiliary Space: O(1)
(Excluding result Linked List)


KEY FORMULA:

sum = x + y + carry

digit = sum % 10

carry = sum / 10

====================================
*/
