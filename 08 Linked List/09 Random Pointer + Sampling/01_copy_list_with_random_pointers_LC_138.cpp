
#include <iostream>
#include <unordered_map>
using namespace std;

/*
QUESTION:
A Linked List contains three pointers:
1. val    -> Stores node value.
2. next   -> Points to the next node.
3. random -> Points to any node in the Linked List or NULL.

Create a deep copy of the Linked List.

INPUT:
1 -> 2 -> 3

Random Pointers:
1 -> 3
2 -> 1
3 -> 2

OUTPUT:
A completely independent copy of the original Linked List
with the same next and random connections.
*/

// Step 1: Create Linked List Node
struct ListNode
{
    int val;
    ListNode *next;
    ListNode *random;

    ListNode(int value)
    {
        val = value;
        next = nullptr;
        random = nullptr;
    }
};

class Solution
{
public:
    // APPROACH 1: HASHMAP
    // Time Complexity: O(n)
    // Auxiliary Space: O(n)

    ListNode *copyRandomListHashMap(ListNode *head)
    {
        // Base Case: Empty list requires no copying.
        if (head == nullptr)
        {
            return nullptr;
        }

        // Map original node addresses to their copied node addresses.
        unordered_map<ListNode *, ListNode *> nodeMap;

        // Step 2: Create a Copy of Every Node
        ListNode *current = head;

        while (current != nullptr)
        {
            // Map the original node address to its newly created copy.
            nodeMap[current] = new ListNode(current->val);

            current = current->next;
        }

        // Step 3: Connect Next and Random Pointers
        current = head;

        while (current != nullptr)
        {
            // Connect the next pointer of the copied node.
            nodeMap[current]->next = nodeMap[current->next];

            // Connect the random pointer of the copied node.
            nodeMap[current]->random = nodeMap[current->random];

            current = current->next;
        }

        // Return the copy of the original head.
        return nodeMap[head];
    }

    // APPROACH 2: INTERWEAVING
    // Time Complexity: O(n)
    // Auxiliary Space: O(1)

    ListNode *copyRandomListInterweaving(ListNode *head)
    {
        // Base Case: Empty list requires no copying.
        if (head == nullptr)
        {
            return nullptr;
        }

        // Step 2: Create Copy Nodes Between Original Nodes

        // Original:
        // A -> B -> C

        // After inserting copies:
        // A -> A' -> B -> B' -> C -> C'

        ListNode *current = head;

        while (current != nullptr)
        {
            // Create a copy of the current node.
            ListNode *copy = new ListNode(current->val);

            // Connect the copy to the next original node.
            copy->next = current->next;

            // Insert the copy immediately after the original node.
            current->next = copy;

            // Move to the next original node.
            current = copy->next;
        }

        // Step 3: Assign Random Pointers to Copy Nodes

        // Original node's next points to its copy.
        // Original random node's next points to its copy.

        current = head;

        while (current != nullptr)
        {
            ListNode *copy = current->next;

            // Connect the copy's random pointer.
            if (current->random != nullptr)
            {
                copy->random = current->random->next;
            }

            // Move to the next original node.
            current = copy->next;
        }

        // Step 4: Separate Original and Copied Linked Lists

        // Before:
        // A -> A' -> B -> B' -> C -> C'

        // After:
        // Original: A -> B -> C
        // Copy:     A' -> B' -> C'

        current = head;

        // Store the head of the copied Linked List.
        ListNode *copyHead = head->next;

        while (current != nullptr)
        {
            ListNode *copy = current->next;

            // Restore the original Linked List.
            current->next = copy->next;

            // Connect the copied node to the next copied node.
            if (copy->next != nullptr)
            {
                copy->next = copy->next->next;
            }

            // Move to the next original node.
            current = current->next;
        }

        // Return the head of the copied Linked List.
        return copyHead;
    }
};

// Step 3: Print Linked List with Random Pointers
void printList(ListNode *head)
{
    ListNode *current = head;

    while (current != nullptr)
    {
        cout << "Node: " << current->val;

        if (current->random != nullptr)
        {
            cout << ", Random: " << current->random->val;
        }
        else
        {
            cout << ", Random: NULL";
        }

        cout << endl;

        current = current->next;
    }

    cout << endl;
}

// Step 4: Delete Linked List
void deleteList(ListNode *head)
{
    while (head != nullptr)
    {
        ListNode *temp = head;
        head = head->next;

        delete temp;
    }
}

int main()
{
    // Create Original Linked List.
    ListNode *head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);

    // Assign Random Pointers.
    head->random = head->next->next;
    head->next->random = head;
    head->next->next->random = head->next;

    Solution obj;

    // Print Original Linked List.
    cout << "Original List:\n";
    printList(head);

    // Approach 1: Copy Using HashMap.
    ListNode *copy1 = obj.copyRandomListHashMap(head);

    cout << "Copy Using HashMap:\n";
    printList(copy1);

    // Approach 2: Copy Using Interweaving.
    ListNode *copy2 = obj.copyRandomListInterweaving(head);

    cout << "Copy Using Interweaving:\n";
    printList(copy2);

    // Delete all three independent Linked Lists.
    deleteList(head);
    deleteList(copy1);
    deleteList(copy2);

    return 0;
}

/*
DRY RUN: HASHMAP APPROACH

Original List:
1 -> 2 -> 3

Random:
1 -> 3
2 -> 1
3 -> 2


STEP 1: CREATE COPY NODES

Map original addresses to copied addresses.

Original 1 -> Copy 1'
Original 2 -> Copy 2'
Original 3 -> Copy 3'

STEP 2: CONNECT NEXT POINTERS

1' -> 2'
2' -> 3'
3' -> NULL

STEP 3: CONNECT RANDOM POINTERS

1' -> 3'
2' -> 1'
3' -> 2'

FINAL COPY:

1' -> 2' -> 3'

Both next and random connections are preserved.


DRY RUN: INTERWEAVING APPROACH

ORIGINAL:

1 -> 2 -> 3


STEP 1: INSERT COPY NODES

Insert each copy immediately after its original node.

1 -> 1' -> 2 -> 2' -> 3 -> 3'


STEP 2: CONNECT RANDOM POINTERS

Since every original node is followed by its copy:

original->next = copy

Therefore:

original->random->next = copy of random node

Connections:

1' -> 3'
2' -> 1'
3' -> 2'


STEP 3: SEPARATE BOTH LINKED LISTS

Restore Original:

1 -> 2 -> 3

Extract Copy:

1' -> 2' -> 3'

FINAL RESULT:

Original and copied Linked Lists are independent.


COMPLEXITY:

Let n = Number of nodes.

HASHMAP APPROACH:
Time Complexity: O(n)
Auxiliary Space: O(n)
HashMap stores the mapping of original and copied nodes.

INTERWEAVING APPROACH:
Time Complexity: O(n)
Auxiliary Space: O(1)
No additional HashMap or array is used.

KEY CONCEPTS:

1. HashMap:
   Original Node Address -> Copied Node Address.

2. Interweaving:
   Insert copied nodes immediately after original nodes.

3. Random Connection:
   original->random->next gives the copied random node.

4. Separation:
   Restore the original list and extract the copied list.

IMPORTANT:
Both approaches create independent copied nodes.
Changing the copied list must not modify the original list.
*/
