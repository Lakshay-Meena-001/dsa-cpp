
#include <iostream>
#include <vector>
using namespace std;

/*
QUESTION:
Design a Circular Queue using an Array.

A Circular Queue follows FIFO (First In First Out).

Unlike a normal queue, the last position connects back
to the first position.

OPERATIONS:

1. enQueue(value):
   Insert an element at the rear.

2. deQueue():
   Remove an element from the front.

3. Front():
   Return the front element.

4. Rear():
   Return the rear element.

5. isEmpty():
   Check whether the queue is empty.

6. isFull():
   Check whether the queue is full.

INPUT:
capacity = 5

enQueue(10)
enQueue(20)
enQueue(30)
enQueue(40)
enQueue(50)
deQueue()
deQueue()
enQueue(60)
enQueue(70)

OUTPUT:
Front = 30
Rear = 70

KEY IDEA:
Array + Front + Rear + Size

Circular movement:
(index + 1) % capacity
*/

// Step 1: Create Circular Queue
class MyCircularQueue
{
private:

    // Step 2: Declare Variables
    vector<int> arr;

    int front;
    int rear;
    int size;
    int capacity;

public:

    // Step 3: Constructor
    MyCircularQueue(int k)
    {
        capacity = k;
        arr.resize(k);

        front = 0;
        rear = -1;
        size = 0;
    }

    // Step 4: Insert Element
    bool enQueue(int value)
    {
        if (isFull())
        {
            return false;
        }

        // Move rear circularly
        rear = (rear + 1) % capacity;

        arr[rear] = value;

        size++;

        return true;
    }

    // Step 5: Remove Element
    bool deQueue()
    {
        if (isEmpty())
        {
            return false;
        }

        // Move front circularly
        front = (front + 1) % capacity;

        size--;

        return true;
    }

    // Step 6: Return Front Element
    int Front()
    {
        if (isEmpty())
        {
            return -1;
        }

        return arr[front];
    }

    // Step 7: Return Rear Element
    int Rear()
    {
        if (isEmpty())
        {
            return -1;
        }

        return arr[rear];
    }

    // Step 8: Check Empty
    bool isEmpty()
    {
        return size == 0;
    }

    // Step 9: Check Full
    bool isFull()
    {
        return size == capacity;
    }
};

// Step 10: Main Function
int main()
{
    MyCircularQueue q(5);

    cout << boolalpha;

    cout << "enQueue(10): " << q.enQueue(10) << endl;
    cout << "enQueue(20): " << q.enQueue(20) << endl;
    cout << "enQueue(30): " << q.enQueue(30) << endl;
    cout << "enQueue(40): " << q.enQueue(40) << endl;
    cout << "enQueue(50): " << q.enQueue(50) << endl;

    cout << "Front: " << q.Front() << endl;
    cout << "Rear: " << q.Rear() << endl;

    cout << "isFull: " << q.isFull() << endl;

    cout << "deQueue(): " << q.deQueue() << endl;
    cout << "deQueue(): " << q.deQueue() << endl;

    cout << "Front after deletion: " << q.Front() << endl;
    cout << "Rear after deletion: " << q.Rear() << endl;

    cout << "enQueue(60): " << q.enQueue(60) << endl;
    cout << "enQueue(70): " << q.enQueue(70) << endl;

    cout << "Front: " << q.Front() << endl;
    cout << "Rear: " << q.Rear() << endl;

    return 0;
}

/*
DRY RUN:

CAPACITY = 5

Initial State:

front = 0
rear = -1
size = 0

Queue:
[ _  _  _  _  _ ]


STEP 1: enQueue(10)

rear = ( -1 + 1 ) % 5 = 0

arr[0] = 10
size = 1

Queue:
[ 10  _  _  _  _ ]

front = 0
rear = 0


STEP 2: enQueue(20)

rear = (0 + 1) % 5 = 1

arr[1] = 20
size = 2

Queue:
[ 10  20  _  _  _ ]

front = 0
rear = 1


STEP 3: enQueue(30), enQueue(40), enQueue(50)

Queue:
[ 10  20  30  40  50 ]

front = 0
rear = 4
size = 5

isFull() = true


STEP 4: deQueue()

Remove element at front.

front = (0 + 1) % 5 = 1
size = 4

Logical Queue:
10 removed

[ 10  20  30  40  50 ]

front = 1
rear = 4


STEP 5: deQueue()

front = (1 + 1) % 5 = 2
size = 3

Logical Queue:
20 removed

front = 2
rear = 4

Front = 30
Rear = 50


STEP 6: enQueue(60)

rear = (4 + 1) % 5 = 0

arr[0] = 60
size = 4

Queue:
[ 60  20  30  40  50 ]

front = 2
rear = 0

Notice:
Rear moved from index 4 to index 0.


STEP 7: enQueue(70)

rear = (0 + 1) % 5 = 1

arr[1] = 70
size = 5

Queue:
[ 60  70  30  40  50 ]

front = 2
rear = 1

Logical Queue:
30 -> 40 -> 50 -> 60 -> 70

isFull() = true

FINAL OUTPUT:

Front = 30
Rear = 70


COMPLEXITY:

1. enQueue():
   Time: O(1)

2. deQueue():
   Time: O(1)

3. Front():
   Time: O(1)

4. Rear():
   Time: O(1)

5. isEmpty():
   Time: O(1)

6. isFull():
   Time: O(1)

Space Complexity:
O(k)

Where k = Queue Capacity.

KEY CONCEPTS:

1. Circular Queue follows FIFO.

2. front points to the first valid element.

3. rear points to the last inserted element.

4. size tracks the number of stored elements.

5. Empty condition:
   size == 0

6. Full condition:
   size == capacity

7. Circular movement:
   (index + 1) % capacity

8. Modulo brings the index back to 0
   after reaching capacity - 1.

9. DeQueue does not physically shift elements.

10. Old array values after deletion are irrelevant
    because size and pointers define valid elements.
*/
