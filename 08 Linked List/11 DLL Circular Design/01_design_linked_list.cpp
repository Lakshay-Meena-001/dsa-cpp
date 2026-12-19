
#include <iostream>
using namespace std;

/*
QUESTION:
Design a Singly Linked List class that supports the following operations:

1. get(index): Return the value at the given index.
2. addAtHead(val): Insert a node at the beginning.
3. addAtTail(val): Insert a node at the end.
4. addAtIndex(index, val): Insert a node at the given index.
5. deleteAtIndex(index): Delete the node at the given index.

INPUT:
addAtHead(1)
addAtTail(3)
addAtIndex(1, 2)
get(1)
deleteAtIndex(1)
get(1)

OUTPUT:
2
3

NOTE:
Linked List indexing starts from 0.
*/

// Step 1: Create MyLinkedList Class
class MyLinkedList
{
private:
    // Node structure is private because nodes are managed internally.
    struct Node
    {
        int val;
        Node *next;

        Node(int value)
        {
            val = value;
            next = nullptr;
        }
    };

    Node *head;
    int size;

public:
    // Step 2: Constructor
    // Initialize an empty Linked List.
    MyLinkedList()
    {
        head = nullptr;
        size = 0;
    }

    // Step 3: Get Value at Given Index
    int get(int index)
    {
        // Return -1 if the index is invalid.
        if (index < 0 || index >= size)
        {
            return -1;
        }

        Node *current = head;

        // Move to the node at the required index.
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        return current->val;
    }

    // Step 4: Add Node at Head
    void addAtHead(int val)
    {
        Node *newNode = new Node(val);

        // Connect the new node to the current head.
        newNode->next = head;

        // Update head to the new node.
        head = newNode;

        size++;
    }

    // Step 5: Add Node at Tail
    void addAtTail(int val)
    {
        Node *newNode = new Node(val);

        // If the list is empty, the new node becomes the head.
        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node *current = head;

            // Move to the last node.
            while (current->next != nullptr)
            {
                current = current->next;
            }

            // Connect the last node to the new node.
            current->next = newNode;
        }

        size++;
    }

    // Step 6: Add Node at Given Index
    void addAtIndex(int index, int val)
    {
        // Valid insertion indices are from 0 to size.
        if (index < 0 || index > size)
        {
            return;
        }

        // If index is 0, insert at the head.
        if (index == 0)
        {
            addAtHead(val);
            return;
        }

        Node *current = head;

        // Move to the node just before the insertion position.
        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }

        Node *newNode = new Node(val);

        // Connect the new node to the remaining list.
        newNode->next = current->next;

        // Connect the previous node to the new node.
        current->next = newNode;

        size++;
    }

    // Step 7: Delete Node at Given Index
    void deleteAtIndex(int index)
    {
        // Return if the index is invalid.
        if (index < 0 || index >= size)
        {
            return;
        }

        // If index is 0, update head to the next node.
        if (index == 0)
        {
            Node *temp = head;

            head = head->next;

            // Free memory of the deleted node.
            delete temp;

            size--;
            return;
        }

        Node *current = head;

        // Move to the node just before the target node.
        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }

        // Store the node that needs to be deleted.
        Node *temp = current->next;

        // Bypass the target node.
        current->next = temp->next;

        // Free memory of the deleted node.
        delete temp;

        size--;
    }

    // Step 8: Destructor
    // Free all remaining nodes when the object is destroyed.
    ~MyLinkedList()
    {
        while (head != nullptr)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main()
{
    MyLinkedList list;

    // Create Linked List: 1 -> 3
    list.addAtHead(1);
    list.addAtTail(3);

    // Insert 2 at index 1.
    // Linked List: 1 -> 2 -> 3
    list.addAtIndex(1, 2);

    // Get value at index 1.
    cout << list.get(1) << endl;

    // Delete node at index 1.
    // Linked List: 1 -> 3
    list.deleteAtIndex(1);

    // Get value at index 1.
    cout << list.get(1) << endl;

    return 0;
}

/*
DRY RUN:

Initially:
head = NULL
size = 0

STEP 1: addAtHead(1)

Create node 1.

head = 1
size = 1

List:
1 -> NULL

STEP 2: addAtTail(3)

Create node 3.

Connect last node 1 to node 3.

List:
1 -> 3 -> NULL

size = 2

STEP 3: addAtIndex(1, 2)

index = 1
val = 2

Move current to index - 1 = 0.

current = 1

Create node 2.

newNode->next = current->next

2->next = 3

current->next = newNode

1->next = 2

List:
1 -> 2 -> 3 -> NULL

size = 3

STEP 4: get(1)

Move current to index 1.

current = 2

Return current->val = 2

Output:
2

STEP 5: deleteAtIndex(1)

Move current to index - 1 = 0.

current = 1

temp = current->next

temp = 2

Reconnect:
current->next = temp->next

1->next = 3

Delete node 2.

List:
1 -> 3 -> NULL

size = 2

STEP 6: get(1)

Move current to index 1.

current = 3

Return current->val = 3

Output:
3

FINAL OUTPUT:

2
3

COMPLEXITY:

Let n = Number of nodes.

get(index):
Time: O(n)
Auxiliary Space: O(1)

addAtHead(val):
Time: O(1)
Auxiliary Space: O(1)

addAtTail(val):
Time: O(n)
Auxiliary Space: O(1)

addAtIndex(index, val):
Time: O(n)
Auxiliary Space: O(1)

deleteAtIndex(index):
Time: O(n)
Auxiliary Space: O(1)

Destructor:
Time: O(n)
Auxiliary Space: O(1)

KEY CONCEPTS:

1. head:
   Points to the first node.

2. size:
   Maintains the total number of nodes.

3. addAtHead():
   New node points to the old head.

4. addAtTail():
   Traverse to the last node and connect the new node.

5. addAtIndex():
   Reach the previous node and adjust connections.

6. deleteAtIndex():
   Bypass the target node and free its memory.

7. Destructor:
   Frees all remaining dynamically allocated nodes.

IMPORTANT:
For insertion:
Valid index = 0 to size.

For deletion and get:
Valid index = 0 to size - 1.
*/
