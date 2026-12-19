
#include <iostream>
#include <stack>
using namespace std;

/*
QUESTION:
Flatten a Multilevel Doubly Linked List.

Each node contains:
1. prev  -> Previous node.
2. next  -> Next node.
3. child -> Head of another Doubly Linked List.

Flatten the list in depth-first order.

INPUT:

1 <-> 2 <-> 3
     |
     4 <-> 5
           |
           6

OUTPUT:

1 <-> 2 <-> 4 <-> 5 <-> 6 <-> 3

EXPLANATION:
Whenever a node has a child:
1. Process the child list before the original next node.
2. Connect the child list with the current node.
3. Reconnect the original next node after the child list.
4. Set the child pointer to NULL.
*/


// Step 1: Create Doubly Linked List Node
struct Node
{
    int data;
    Node *prev;
    Node *next;
    Node *child;

    Node(int value)
    {
        data = value;
        prev = nullptr;
        next = nullptr;
        child = nullptr;
    }
};


class Solution
{
public:

    // APPROACH 1: ITERATIVE USING STACK
    // Time Complexity: O(n)
    // Auxiliary Space: O(n)

    Node *flattenStack(Node *head)
    {
        // Base Case: Empty list requires no flattening.
        if (head == nullptr)
        {
            return nullptr;
        }

        stack<Node *> st;

        Node *current = head;

        while (current != nullptr)
        {
            // Step 2: Check Whether Current Node Has a Child.
            if (current->child != nullptr)
            {
                // Save the original next node for later.
                if (current->next != nullptr)
                {
                    st.push(current->next);
                }

                // Attach child list immediately after current node.
                current->next = current->child;
                current->child->prev = current;

                // Remove the child pointer after connecting the list.
                current->child = nullptr;
            }

            // Step 3: Restore Original Next When Current Chain Ends.
            if (current->next == nullptr && !st.empty())
            {
                Node *nextNode = st.top();
                st.pop();

                // Connect the saved node to the current node.
                current->next = nextNode;
                nextNode->prev = current;
            }

            // Move to the next node.
            current = current->next;
        }

        return head;
    }


    // APPROACH 2: RECURSIVE USING TAIL
    // Time Complexity: O(n)
    // Auxiliary Space: O(d)
    // d = Maximum child nesting depth.

    // Returns the tail of the flattened Linked List.
    Node *flattenHelper(Node *head)
    {
        // Base Case: Empty list has no tail.
        if (head == nullptr)
        {
            return nullptr;
        }

        Node *current = head;
        Node *tail = head;

        while (current != nullptr)
        {
            // Step 2: Check Whether Current Node Has a Child.
            if (current->child != nullptr)
            {
                // Save the original next node.
                Node *nextNode = current->next;

                // Store the child list head.
                Node *childHead = current->child;

                // Recursively flatten the child list and get its tail.
                Node *childTail = flattenHelper(childHead);

                // Attach the flattened child list after current node.
                current->next = childHead;
                childHead->prev = current;

                // Remove the child pointer.
                current->child = nullptr;

                // Reconnect the original next node after the child tail.
                if (nextNode != nullptr)
                {
                    childTail->next = nextNode;
                    nextNode->prev = childTail;
                }

                // Update tail and continue from the child tail.
                tail = childTail;
                current = childTail;
            }
            else
            {
                // No child exists, so move to the next node.
                tail = current;
                current = current->next;
            }
        }

        // Return the last node of the flattened list.
        return tail;
    }


    // Step 3: Wrapper Function
    Node *flattenRecursive(Node *head)
    {
        if (head == nullptr)
        {
            return nullptr;
        }

        // Flatten the entire list.
        flattenHelper(head);

        return head;
    }
};


// Step 4: Print Flattened Doubly Linked List
void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " ";
        head = head->next;
    }

    cout << endl;
}


// Step 5: Create the Same Multilevel Linked List
Node *createList()
{
    Node *n1 = new Node(1);
    Node *n2 = new Node(2);
    Node *n3 = new Node(3);

    Node *n4 = new Node(4);
    Node *n5 = new Node(5);

    Node *n6 = new Node(6);

    // Main Linked List: 1 <-> 2 <-> 3
    n1->next = n2;
    n2->prev = n1;

    n2->next = n3;
    n3->prev = n2;

    // Child List of Node 2: 4 <-> 5
    n2->child = n4;

    n4->next = n5;
    n5->prev = n4;

    // Child List of Node 5: 6
    n5->child = n6;

    return n1;
}


// Step 6: Delete All Nodes
void deleteList(Node *head)
{
    while (head != nullptr)
    {
        Node *temp = head;
        head = head->next;

        delete temp;
    }
}


int main()
{
    Solution obj;

    // APPROACH 1: ITERATIVE STACK
    Node *head1 = createList();

    cout << "Iterative Stack Version:\n";

    cout << "Before Flatten: ";
    printList(head1);

    head1 = obj.flattenStack(head1);

    cout << "After Flatten: ";
    printList(head1);

    deleteList(head1);


    // APPROACH 2: RECURSIVE
    Node *head2 = createList();

    cout << "\nRecursive Version:\n";

    cout << "Before Flatten: ";
    printList(head2);

    head2 = obj.flattenRecursive(head2);

    cout << "After Flatten: ";
    printList(head2);

    deleteList(head2);

    return 0;
}


/*
DRY RUN: ITERATIVE STACK

INPUT:

1 <-> 2 <-> 3
     |
     4 <-> 5
           |
           6


STEP 1: CURRENT = 1

No child exists.

Move to 2.


STEP 2: CURRENT = 2

Child = 4
Original next = 3

Push 3 into stack.

Attach child:

2 -> 4

Remove child pointer.

Move to 4.


STEP 3: CURRENT = 4

No child exists.

Move to 5.


STEP 4: CURRENT = 5

Child = 6
Original next = NULL

Attach child:

5 -> 6

Remove child pointer.

Move to 6.


STEP 5: CURRENT = 6

Next = NULL

Stack contains 3.

Pop 3 and reconnect:

6 -> 3

Move to 3.


STEP 6: CURRENT = 3

No child exists.

Move to NULL.

Loop ends.


FINAL OUTPUT:

1 <-> 2 <-> 4 <-> 5 <-> 6 <-> 3


DRY RUN: RECURSIVE APPROACH

STEP 1:

Start from node 1.

Move to node 2.


STEP 2:

Node 2 has child 4.

Save original next = 3.

Call:

flattenHelper(4)


STEP 3:

Node 4 has no child.

Move to node 5.

Node 5 has child 6.

Save original next = NULL.

Call:

flattenHelper(6)


STEP 4:

Node 6 has no child.

It becomes the tail.

Return node 6.


STEP 5:

Reconnect child list of node 5.

5 -> 6

Return tail = 6.


STEP 6:

Reconnect child list of node 2.

2 -> 4 -> 5 -> 6

Reconnect original next node 3.

6 -> 3

Final List:

1 <-> 2 <-> 4 <-> 5 <-> 6 <-> 3


COMPLEXITY:

Let n = Total number of nodes.
Let d = Maximum child nesting depth.

ITERATIVE STACK:
Time Complexity: O(n)
Auxiliary Space: O(n) in the worst case.

RECURSIVE:
Time Complexity: O(n)
Auxiliary Space: O(d) for recursive calls.

KEY CONCEPTS:

1. Stack:
   Saves original next nodes while processing child lists.

2. Recursion:
   Completely flattens a child list before reconnecting
   the original next node.

3. Doubly Linked List:
   Both next and prev pointers must be updated.

4. Child Pointer:
   Must become NULL after flattening.

IMPORTANT:
Flattening follows depth-first order.
Child lists are processed before the original next nodes.
*/
