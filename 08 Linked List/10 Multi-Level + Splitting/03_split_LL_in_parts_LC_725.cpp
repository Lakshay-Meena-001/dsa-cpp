
#include <iostream>
#include <vector>
using namespace std;

/*
QUESTION:
Split a Singly Linked List into k consecutive parts.

The parts should be as equal in size as possible.

Conditions:
1. The difference between the sizes of any two parts must not exceed 1.
2. Earlier parts should contain more nodes when extra nodes exist.
3. If k is greater than the number of nodes, remaining parts will be NULL.

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> 10

k = 3

OUTPUT:
Part 1: 1 -> 2 -> 3 -> 4
Part 2: 5 -> 6 -> 7
Part 3: 8 -> 9 -> 10
*/

// Step 1: Create Linked List Node
struct Node
{
    int data;
    Node *next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

// Step 2: Split Linked List into K Parts
vector<Node *> splitListToParts(Node *head, int k)
{
    // Store the head of each part.
    // Initially, all parts are empty.
    vector<Node *> result(k, nullptr);

    // Step 3: Count Total Nodes
    int n = 0;

    Node *current = head;

    while (current != nullptr)
    {
        n++;
        current = current->next;
    }

    // Step 4: Calculate Size of Each Part
    int baseSize = n / k;
    int extraNodes = n % k;

    // Step 5: Create K Parts
    current = head;

    for (int i = 0; i < k; i++)
    {
        // If no nodes are left, remaining parts stay NULL.
        if (current == nullptr)
        {
            break;
        }

        // Store the starting node of the current part.
        result[i] = current;

        int partSize = baseSize;

        // Distribute one extra node to each earlier part.
        if (extraNodes > 0)
        {
            partSize++;
            extraNodes--;
        }

        // Move current to the last node of this part.
        for (int j = 1; j < partSize; j++)
        {
            current = current->next;
        }

        // Save the starting node of the next part.
        Node *nextPart = current->next;

        // Break the connection to separate the current part.
        current->next = nullptr;

        // Start processing the next part.
        current = nextPart;
    }

    return result;
}

// Step 6: Print Each Part
void printPart(Node *head)
{
    Node *current = head;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

int main()
{
    // Create the original Linked List.
    Node *head = new Node(1);

    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);
    head->next->next->next->next->next = new Node(6);
    head->next->next->next->next->next->next = new Node(7);
    head->next->next->next->next->next->next->next = new Node(8);
    head->next->next->next->next->next->next->next->next = new Node(9);
    head->next->next->next->next->next->next->next->next->next = new Node(10);

    int k = 3;

    // Split the Linked List into K parts.
    vector<Node *> parts = splitListToParts(head, k);

    // Print all K parts.
    cout << "Split Linked List:" << endl;

    for (int i = 0; i < k; i++)
    {
        cout << "Part " << i + 1 << ": ";
        printPart(parts[i]);
    }

    return 0;
}

/*
DRY RUN:

INPUT:
1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> 10

k = 3

STEP 1: Count Total Nodes

n = 10

STEP 2: Calculate Part Sizes

baseSize = n / k = 10 / 3 = 3

extraNodes = n % k = 10 % 3 = 1

Part sizes:
Part 1 = 4 nodes
Part 2 = 3 nodes
Part 3 = 3 nodes

STEP 3: Create Part 1

current = 1

partSize = 3 + 1 = 4

Move current to the 4th node:

1 -> 2 -> 3 -> 4

Save nextPart = 5

Break connection:
4->next = NULL

Part 1:
1 -> 2 -> 3 -> 4

current = 5

STEP 4: Create Part 2

current = 5

partSize = 3

Move current to the 3rd node:

5 -> 6 -> 7

Save nextPart = 8

Break connection:
7->next = NULL

Part 2:
5 -> 6 -> 7

current = 8

STEP 5: Create Part 3

current = 8

partSize = 3

Move current to the 3rd node:

8 -> 9 -> 10

Save nextPart = NULL

Break connection:
10->next = NULL

Part 3:
8 -> 9 -> 10

FINAL OUTPUT:

Part 1: 1 2 3 4
Part 2: 5 6 7
Part 3: 8 9 10

COMPLEXITY:

Let:
n = Total number of nodes
k = Number of parts

Time Complexity: O(n + k)
O(n) for counting and splitting nodes.
O(k) for initializing and returning the parts.

Auxiliary Space: O(1)
Only a constant number of extra pointers and variables are used.

Output Space: O(k)
The result vector stores the head pointer of each part.

KEY CONCEPTS:

1. baseSize = n / k
   Minimum number of nodes in each part.

2. extraNodes = n % k
   Remaining nodes distributed among earlier parts.

3. nextPart = current->next
   Save the next part's starting node before breaking the link.

4. current->next = nullptr
   Separate the current part from the remaining Linked List.

IMPORTANT:
Always save nextPart before breaking the connection.
Otherwise, the remaining Linked List can become inaccessible.

The solution assumes k >= 1.
*/
