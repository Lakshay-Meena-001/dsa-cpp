
#include <iostream>
#include <unordered_map>
using namespace std;

/*
QUESTION:
Implement an LFU (Least Frequently Used) Cache.

The cache supports two operations:

1. get(key):
   Return the value if key exists.
   Otherwise, return -1.

2. put(key, value):
   Insert a new key-value pair or update an existing key.

EVICTION RULE:
When cache is full:
1. Remove the key with the lowest frequency.
2. If multiple keys have the same frequency,
   remove the least recently used key among them.

INPUT:
capacity = 3

put(1, 10)
put(2, 20)
put(3, 30)
get(1)
get(1)
get(2)
put(4, 40)

OUTPUT:
Key 3 is evicted because its frequency is lowest.

KEY IDEA:
HashMap + Doubly Linked List

keyTable:
key -> Node*

freqTable:
frequency -> {dummyHead, dummyTail}

Each frequency has its own Doubly Linked List.
Most recently used node stays at the front.
Least recently used node stays at the back.
*/

// Step 1: Create LFU Cache
class LFUCache
{
private:

    // Step 2: Create Node
    struct Node
    {
        int key;
        int value;
        int freq;

        Node *prev;
        Node *next;

        Node(int k, int v)
        {
            key = k;
            value = v;
            freq = 1;

            prev = nullptr;
            next = nullptr;
        }
    };

    // Step 3: Create HashMaps
    unordered_map<int, Node *> keyTable;

    unordered_map<int, pair<Node *, Node *>> freqTable;

    int minFreq;
    int capacity;

    // Step 4: Create DLL for a Frequency
    void createList(int freq)
    {
        if (freqTable.find(freq) != freqTable.end())
        {
            return;
        }

        Node *head = new Node(-1, -1);
        Node *tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;

        freqTable[freq] = {head, tail};
    }

    // Step 5: Remove Node from DLL
    void removeNode(Node *node)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Step 6: Insert Node at Front
    void insertAtFront(Node *node, int freq)
    {
        createList(freq);

        Node *head = freqTable[freq].first;

        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

    // Step 7: Remove Least Recently Used Node
    Node *removeLRU(int freq)
    {
        Node *tail = freqTable[freq].second;

        Node *lruNode = tail->prev;

        removeNode(lruNode);

        return lruNode;
    }

    // Step 8: Increase Frequency
    void increaseFrequency(Node *node)
    {
        int oldFreq = node->freq;

        removeNode(node);

        // Update minimum frequency if old list becomes empty
        if (oldFreq == minFreq)
        {
            Node *head = freqTable[oldFreq].first;
            Node *tail = freqTable[oldFreq].second;

            if (head->next == tail)
            {
                minFreq++;
            }
        }

        node->freq++;

        insertAtFront(node, node->freq);
    }

public:

    // Step 9: Constructor
    LFUCache(int capacity)
    {
        this->capacity = capacity;
        minFreq = 0;
    }

    // Step 10: Get
    int get(int key)
    {
        if (keyTable.find(key) == keyTable.end())
        {
            return -1;
        }

        Node *node = keyTable[key];

        // Accessing a key increases its frequency
        increaseFrequency(node);

        return node->value;
    }

    // Step 11: Put
    void put(int key, int value)
    {
        if (capacity == 0)
        {
            return;
        }

        // Case 1: Key already exists
        if (keyTable.find(key) != keyTable.end())
        {
            Node *node = keyTable[key];

            node->value = value;

            increaseFrequency(node);

            return;
        }

        // Case 2: Cache is full
        if (keyTable.size() == capacity)
        {
            Node *lruNode = removeLRU(minFreq);

            keyTable.erase(lruNode->key);

            delete lruNode;
        }

        // Case 3: Insert new node
        Node *newNode = new Node(key, value);

        keyTable[key] = newNode;

        minFreq = 1;

        insertAtFront(newNode, 1);
    }

    // Step 12: Display Cache
    void display()
    {
        cout << "\n----------------------\n";

        for (auto &entry : freqTable)
        {
            int freq = entry.first;

            Node *head = entry.second.first;
            Node *tail = entry.second.second;

            if (head->next == tail)
            {
                continue;
            }

            cout << "Freq " << freq << ": ";

            Node *current = head->next;

            while (current != tail)
            {
                cout << current->key
                     << "(" << current->freq << ") ";

                current = current->next;
            }

            cout << endl;
        }

        cout << "minFreq = " << minFreq << endl;

        cout << "----------------------\n";
    }

    // Step 13: Destructor
    ~LFUCache()
    {
        for (auto &entry : freqTable)
        {
            Node *current = entry.second.first;

            while (current != nullptr)
            {
                Node *nextNode = current->next;

                delete current;

                current = nextNode;
            }
        }
    }
};

// Step 14: Main Function
int main()
{
    LFUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);

    cout << "After inserting 1, 2, 3:";
    cache.display();

    cout << "\nget(1) = " << cache.get(1) << endl;
    cache.display();

    cout << "\nget(1) = " << cache.get(1) << endl;
    cache.display();

    cout << "\nget(2) = " << cache.get(2) << endl;
    cache.display();

    cout << "\nput(4, 40)" << endl;

    cache.put(4, 40);
    cache.display();

    cout << "\nget(3) = " << cache.get(3) << endl;
    cout << "get(4) = " << cache.get(4) << endl;

    return 0;
}

/*
DRY RUN:

CAPACITY = 3

STEP 1: Insert 1, 2, 3

put(1, 10)
put(2, 20)
put(3, 30)

All new nodes start with frequency = 1.

Freq 1:
3 -> 2 -> 1

minFreq = 1


STEP 2: get(1)

get(1) returns 10.

Frequency of key 1 increases from 1 to 2.

Freq 1:
3 -> 2

Freq 2:
1

minFreq = 1


STEP 3: get(1)

get(1) returns 10.

Frequency of key 1 increases from 2 to 3.

Freq 1:
3 -> 2

Freq 3:
1

minFreq = 1


STEP 4: get(2)

get(2) returns 20.

Frequency of key 2 increases from 1 to 2.

Freq 1:
3

Freq 2:
2

Freq 3:
1

minFreq = 1


STEP 5: put(4, 40)

Cache is full.

Current frequencies:

Key 3 -> Frequency 1
Key 2 -> Frequency 2
Key 1 -> Frequency 3

Minimum frequency = 1.

Therefore, key 3 is evicted.

Insert key 4 with frequency 1.

Freq 1:
4

Freq 2:
2

Freq 3:
1

minFreq = 1


STEP 6: Final Access

get(3) returns -1 because key 3 was evicted.

get(4) returns 40.

Frequency of key 4 increases from 1 to 2.

Final state:

Freq 2:
4 -> 2

Freq 3:
1

minFreq = 2


COMPLEXITY:

Let C = Cache Capacity.

1. get(key):
   Average Time: O(1)

   HashMap lookup takes O(1) average time.
   DLL removal and insertion take O(1).

2. put(key, value):
   Average Time: O(1)

   HashMap lookup, insertion and deletion take O(1) average time.
   DLL insertion and eviction take O(1).

3. Space Complexity:
   O(C)

   At most C actual cache nodes are stored.
   Frequency lists and dummy nodes also require O(C) space.

KEY CONCEPTS:

1. LFU means Least Frequently Used.

2. LRU is used as a tie-breaker when frequencies are equal.

3. keyTable provides direct access to a node using its key.

4. freqTable maintains a separate DLL for every frequency.

5. Every new node starts with frequency 1.

6. Every successful get() increases frequency.

7. Updating an existing key through put() also increases frequency.

8. minFreq always tracks the minimum frequency currently present.

9. New nodes are inserted at the front of their frequency list.

10. The node at the back is the LRU node.

11. HashMap + Doubly Linked List makes get() and put() O(1) average time.
*/
