
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

/*
QUESTION:
Design a class that returns a random node value from a Linked List.

Every node should have an equal probability of being selected.

INPUT:
1 -> 2 -> 3 -> 4 -> 5

OUTPUT:
Random Node: Any value from 1 to 5

EXPLANATION:
Two approaches:

1. Vector:
   Store all node values in a vector and select a random index.

2. Length + Random Index:
   Calculate Linked List length, generate a random index,
   and traverse to that position.
*/


// Step 1: Create Linked List Node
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


// APPROACH 1: VECTOR / ARRAY
// Time Complexity: Constructor O(n), getRandom() O(1)
// Auxiliary Space: O(n)

class RandomNodeVector
{
private:
    vector<int> values;

public:

    // Step 2: Store All Linked List Values in Vector
    RandomNodeVector(ListNode *head)
    {
        while (head != nullptr)
        {
            values.push_back(head->val);
            head = head->next;
        }
    }

    // Step 3: Return a Random Node Value
    int getRandom()
    {
        // Generate a random index between 0 and size - 1.
        int index = rand() % values.size();

        return values[index];
    }
};


// APPROACH 2: LENGTH + RANDOM INDEX
// Time Complexity: Constructor O(n), getRandom() O(n)
// Auxiliary Space: O(1)

class RandomNodeLength
{
private:
    ListNode *head;
    int length;

public:

    // Step 2: Calculate the Length of Linked List
    RandomNodeLength(ListNode *head)
    {
        this->head = head;
        length = 0;

        ListNode *current = head;

        while (current != nullptr)
        {
            length++;
            current = current->next;
        }
    }

    // Step 3: Return a Random Node Value
    int getRandom()
    {
        // Generate a random index between 0 and length - 1.
        int index = rand() % length;

        ListNode *current = head;

        // Traverse to the randomly selected index.
        while (index > 0)
        {
            current = current->next;
            index--;
        }

        return current->val;
    }
};


// Step 4: Print Linked List
void printList(ListNode *head)
{
    ListNode *current = head;

    while (current != nullptr)
    {
        cout << current->val;

        if (current->next != nullptr)
        {
            cout << " -> ";
        }

        current = current->next;
    }

    cout << endl;
}


// Step 5: Delete Linked List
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
    // Initialize random number generator.
    srand(time(0));

    // Create Linked List:
    // 1 -> 2 -> 3 -> 4 -> 5

    ListNode *head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);

    // Print Original Linked List.
    cout << "Linked List: ";
    printList(head);


    // APPROACH 1: VECTOR

    cout << "\nApproach 1: Vector\n";

    RandomNodeVector solution1(head);

    cout << "Random Node: " << solution1.getRandom() << endl;
    cout << "Random Node: " << solution1.getRandom() << endl;
    cout << "Random Node: " << solution1.getRandom() << endl;


    // APPROACH 2: LENGTH + RANDOM INDEX

    cout << "\nApproach 2: Length + Random Index\n";

    RandomNodeLength solution2(head);

    cout << "Random Node: " << solution2.getRandom() << endl;
    cout << "Random Node: " << solution2.getRandom() << endl;
    cout << "Random Node: " << solution2.getRandom() << endl;


    // Free dynamically allocated memory.
    deleteList(head);

    return 0;
}


/*
DRY RUN:

INPUT:
1 -> 2 -> 3 -> 4 -> 5

Length = 5


APPROACH 1: VECTOR

STEP 1: STORE VALUES

values = [1, 2, 3, 4, 5]

STEP 2: GENERATE RANDOM INDEX

Suppose:

index = 2

values[2] = 3

Random Node = 3

Every getRandom() call generates a new index.


APPROACH 2: LENGTH + RANDOM INDEX

STEP 1: CALCULATE LENGTH

Traverse the Linked List:

1 -> 2 -> 3 -> 4 -> 5

length = 5

STEP 2: GENERATE RANDOM INDEX

Suppose:

index = 3

Start:
current = 1

Move 1:
current = 2

Move 2:
current = 3

Move 3:
current = 4

index = 0

Return current->val = 4

Random Node = 4


COMPLEXITY:

APPROACH 1: VECTOR

Constructor:
Time = O(n)

getRandom():
Time = O(1)

Auxiliary Space = O(n)


APPROACH 2: LENGTH + RANDOM INDEX

Constructor:
Time = O(n)

getRandom():
Time = O(n) worst case

Auxiliary Space = O(1)


KEY CONCEPTS:

1. Vector:
   Random index directly accesses an element.

2. Linked List:
   Random index requires traversal from the head.

3. srand(time(0)):
   Initializes the basic random number generator.

4. rand() % n:
   Generates an index between 0 and n - 1.

IMPORTANT:
Both approaches assume the Linked List is non-empty.
*/
