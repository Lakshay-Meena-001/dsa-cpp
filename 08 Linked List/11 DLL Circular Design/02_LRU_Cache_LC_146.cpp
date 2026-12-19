
#include <iostream>
#include <unordered_map>
using namespace std;

/*
QUESTION:
Design an LRU (Least Recently Used) Cache.

Implement two operations:

1. get(key):
   Return the value if the key exists.
   Otherwise, return -1.
   The accessed key becomes Most Recently Used (MRU).

2. put(key, value):
   Insert or update the key-value pair.
   If the cache exceeds its capacity, remove the
   Least Recently Used (LRU) key.

INPUT:
capacity = 2

put(1, 10)
put(2, 20)
get(1)
put(3, 30)
get(2)
get(3)
put(4, 40)

OUTPUT:
get(1) = 10
get(2) = -1
get(3) = 30

Final Cache:
[4:40] [3:30]

EXPLANATION:
HashMap provides fast access to nodes using keys.
Doubly Linked List maintains the usage order.

Head side = Most Recently Used (MRU)
Tail side = Least Recently Used (LRU)
*/

// Step 1: Create LRU Cache Class
class LRUCache
{
private:
    // Each node stores key-value pair and DLL connections.
    struct Node
    {
        int key;
        int value;

        Node *prev;
        Node *next;

        Node(int k, int v)
        {
            key = k;
            value = v;
            prev = nullptr;
            next = nullptr;
        }
    };

    // Maps each key to its corresponding DLL node.
    unordered_map<int, Node *> nodeMap;

    int capacity;

    // Dummy nodes simplify insertion and deletion.
    Node *head;
    Node *tail;

    // Step 2: Remove a Node from Doubly Linked List
    void removeNode(Node *node)
    {
        // Connect the previous and next nodes,
        // bypassing the given node.
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Step 3: Insert Node Immediately After Dummy Head
    void addAfterHead(Node *node)
    {
        // Connect the new node with the current first node.
        node->next = head->next;
        node->prev = head;

        // Update surrounding nodes' pointers.
        head->next->prev = node;
        head->next = node;
    }

public:
    // Step 4: Constructor
    LRUCache(int cap)
    {
        capacity = cap;

        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        // Initially, both dummy nodes are connected.
        head->next = tail;
        tail->prev = head;
    }

    // Step 5: Get Value Using Key
    int get(int key)
    {
        // If key does not exist, return -1.
        if (nodeMap.find(key) == nodeMap.end())
        {
            return -1;
        }

        // Get the corresponding node from HashMap.
        Node *node = nodeMap[key];

        // This node is recently accessed.
        // Move it to the MRU position.
        removeNode(node);
        addAfterHead(node);

        return node->value;
    }

    // Step 6: Insert or Update Key-Value Pair
    void put(int key, int value)
    {
        // No insertion is possible when capacity is zero or negative.
        if (capacity <= 0)
        {
            return;
        }

        // Case 1: Key already exists.
        if (nodeMap.find(key) != nodeMap.end())
        {
            Node *node = nodeMap[key];

            // Update the existing value.
            node->value = value;

            // Move updated node to the MRU position.
            removeNode(node);
            addAfterHead(node);

            return;
        }

        // Case 2: Cache is full.
        if (nodeMap.size() == capacity)
        {
            // Node immediately before dummy tail is the LRU node.
            Node *lruNode = tail->prev;

            // Remove LRU node from Doubly Linked List.
            removeNode(lruNode);

            // Remove its key from HashMap.
            nodeMap.erase(lruNode->key);

            // Free memory of the evicted node.
            delete lruNode;
        }

        // Case 3: Create and insert a new node.
        Node *newNode = new Node(key, value);

        // New node becomes the MRU node.
        addAfterHead(newNode);

        // Store its address in HashMap.
        nodeMap[key] = newNode;
    }

    // Step 7: Display Cache from MRU to LRU
    void display()
    {
        Node *current = head->next;

        cout << "MRU -> ";

        while (current != tail)
        {
            cout << "[" << current->key << ":" << current->value << "] ";

            current = current->next;
        }

        cout << "<- LRU" << endl;
    }

    // Step 8: Destructor
    // Free all remaining DLL nodes, including dummy nodes.
    ~LRUCache()
    {
        Node *current = head;

        while (current != nullptr)
        {
            Node *nextNode = current->next;

            delete current;

            current = nextNode;
        }
    }
};

int main()
{
    LRUCache cache(2);

    cout << "put(1, 10)" << endl;
    cache.put(1, 10);
    cache.display();

    cout << "\nput(2, 20)" << endl;
    cache.put(2, 20);
    cache.display();

    cout << "\nget(1)" << endl;
    cout << "Value = " << cache.get(1) << endl;
    cache.display();

    cout << "\nput(3, 30)" << endl;
    cache.put(3, 30);
    cache.display();

    cout << "\nget(2)" << endl;
    cout << "Value = " << cache.get(2) << endl;

    cout << "\nget(3)" << endl;
    cout << "Value = " << cache.get(3) << endl;
    cache.display();

    cout << "\nput(4, 40)" << endl;
    cache.put(4, 40);
    cache.display();

    return 0;
}

/*
DRY RUN:

CAPACITY = 2

Initially:
Cache = Empty

STEP 1: put(1, 10)

Create node [1:10].

Insert after dummy head.

Cache:
MRU -> [1:10] <- LRU

STEP 2: put(2, 20)

Create node [2:20].

Insert after dummy head.

Cache:
MRU -> [2:20] [1:10] <- LRU

STEP 3: get(1)

Key 1 exists.

Get node [1:10] from HashMap.

Remove it from its current position.
Insert it immediately after dummy head.

Return value = 10

Cache:
MRU -> [1:10] [2:20] <- LRU

STEP 4: put(3, 30)

Key 3 does not exist.

Cache size = 2
Capacity = 2

Cache is full.

LRU node = [2:20]

Evict node [2:20].

Remove it from DLL.
Remove key 2 from HashMap.
Free its memory.

Create and insert [3:30] at MRU position.

Cache:
MRU -> [3:30] [1:10] <- LRU

STEP 5: get(2)

Key 2 does not exist.

Return -1.

Cache remains unchanged:
MRU -> [3:30] [1:10] <- LRU

STEP 6: get(3)

Key 3 exists.

Move [3:30] to MRU position.

Return value = 30.

Cache:
MRU -> [3:30] [1:10] <- LRU

STEP 7: put(4, 40)

Key 4 does not exist.

Cache is full.

LRU node = [1:10]

Evict node [1:10].

Remove it from DLL and HashMap.
Free its memory.

Create and insert [4:40] at MRU position.

FINAL CACHE:

MRU -> [4:40] [3:30] <- LRU


COMPLEXITY:

Let n = Number of nodes in the cache.

get(key):
Average Time Complexity: O(1)
HashMap lookup + DLL removal and insertion.

put(key, value):
Average Time Complexity: O(1)
HashMap lookup + DLL operations.

Space Complexity: O(capacity)
HashMap stores at most capacity entries.
Doubly Linked List stores at most capacity nodes.

KEY CONCEPTS:

1. HashMap:
   key -> Node address

   Provides O(1) average lookup.

2. Doubly Linked List:
   Maintains the usage order.

3. MRU:
   Most Recently Used node.
   Always placed immediately after dummy head.

4. LRU:
   Least Recently Used node.
   Always placed immediately before dummy tail.

5. get():
   Access node -> Move to MRU -> Return value.

6. put():
   Existing key -> Update and move to MRU.
   New key -> Evict LRU if full -> Insert at MRU.

7. Dummy Nodes:
   Avoid special handling for insertion and deletion
   at the beginning and end of the list.

IMPORTANT:
HashMap provides fast access.
Doubly Linked List provides fast insertion and deletion.

Together they implement LRU Cache in O(1) average time
for both get() and put().
*/
