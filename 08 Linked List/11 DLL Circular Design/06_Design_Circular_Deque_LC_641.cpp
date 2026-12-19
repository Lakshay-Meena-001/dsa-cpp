
#include <iostream>
#include <vector>
using namespace std;

/*
QUESTION:
Design a Circular Deque using an Array.

Deque means Double Ended Queue.

Insertion and deletion are possible from both ends.

OPERATIONS:

1. insertFront(value):
   Insert element at the front.

2. insertLast(value):
   Insert element at the rear.

3. deleteFront():
   Remove element from the front.

4. deleteLast():
   Remove element from the rear.

5. getFront():
   Return the front element.

6. getRear():
   Return the rear element.

7. isEmpty():
   Check whether deque is empty.

8. isFull():
   Check whether deque is full.

KEY IDEA:
Array + Front + Rear + Size

Circular movement:
Next index     = (index + 1) % capacity
Previous index = (index - 1 + capacity) % capacity
*/

// Step 1: Create Circular Deque
class MyCircularDeque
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
    MyCircularDeque(int k)
    {
        capacity = k;
        arr.resize(k);

        front = 0;
        rear = -1;
        size = 0;
    }

    // Step 4: Insert at Front
    bool insertFront(int value)
    {
        if (isFull())
        {
            return false;
        }

        // Handle empty deque
        if (isEmpty())
        {
            front = 0;
            rear = 0;
        }
        else
        {
            // Move front backward circularly
            front = (front - 1 + capacity) % capacity;
        }

        arr[front] = value;

        size++;

        return true;
    }

    // Step 5: Insert at Rear
    bool insertLast(int value)
    {
        if (isFull())
        {
            return false;
        }

        // Handle empty deque
        if (isEmpty())
        {
            front = 0;
            rear = 0;
        }
        else
        {
            // Move rear forward circularly
            rear = (rear + 1) % capacity;
        }

        arr[rear] = value;

        size++;

        return true;
    }

    // Step 6: Delete from Front
    bool deleteFront()
    {
        if (isEmpty())
        {
            return false;
        }

        if (size == 1)
        {
            front = 0;
            rear = -1;
        }
        else
        {
            front = (front + 1) % capacity;
        }

        size--;

        return true;
    }

    // Step 7: Delete from Rear
    bool deleteLast()
    {
        if (isEmpty())
        {
            return false;
        }

        if (size == 1)
        {
            front = 0;
            rear = -1;
        }
        else
        {
            rear = (rear - 1 + capacity) % capacity;
        }

        size--;

        return true;
    }

    // Step 8: Get Front Element
    int getFront()
    {
        if (isEmpty())
        {
            return -1;
        }

        return arr[front];
    }

    // Step 9: Get Rear Element
    int getRear()
    {
        if (isEmpty())
        {
            return -1;
        }

        return arr[rear];
    }

    // Step 10: Check Empty
    bool isEmpty()
    {
        return size == 0;
    }

    // Step 11: Check Full
    bool isFull()
    {
        return size == capacity;
    }
};

// Step 12: Main Function
int main()
{
    MyCircularDeque deque(5);

    cout << boolalpha;

    cout << "insertLast(10): "
         << deque.insertLast(10) << endl;

    cout << "insertLast(20): "
         << deque.insertLast(20) << endl;

    cout << "insertLast(30): "
         << deque.insertLast(30) << endl;

    cout << "insertFront(5): "
         << deque.insertFront(5) << endl;

    cout << "insertFront(1): "
         << deque.insertFront(1) << endl;

    cout << "Front: "
         << deque.getFront() << endl;

    cout << "Rear: "
         << deque.getRear() << endl;

    cout << "deleteFront(): "
         << deque.deleteFront() << endl;

    cout << "Front after delete: "
         << deque.getFront() << endl;

    cout << "deleteLast(): "
         << deque.deleteLast() << endl;

    cout << "Rear after delete: "
         << deque.getRear() << endl;

    return 0;
}

/*
DRY RUN:

CAPACITY = 5

Initial State:

front = 0
rear = -1
size = 0

Array:
[ _  _  _  _  _ ]


STEP 1: insertLast(10)

Deque is empty.

front = 0
rear = 0

arr[0] = 10
size = 1

Logical Deque:
10


STEP 2: insertLast(20)

rear = (0 + 1) % 5 = 1

arr[1] = 20
size = 2

Logical Deque:
10 -> 20


STEP 3: insertLast(30)

rear = (1 + 1) % 5 = 2

arr[2] = 30
size = 3

Logical Deque:
10 -> 20 -> 30


STEP 4: insertFront(5)

front = (0 - 1 + 5) % 5 = 4

arr[4] = 5
size = 4

Logical Deque:
5 -> 10 -> 20 -> 30

front = 4
rear = 2


STEP 5: insertFront(1)

front = (4 - 1 + 5) % 5 = 3

arr[3] = 1
size = 5

Logical Deque:
1 -> 5 -> 10 -> 20 -> 30

front = 3
rear = 2

isFull() = true


STEP 6: getFront() and getRear()

getFront() = arr[3] = 1

getRear() = arr[2] = 30


STEP 7: deleteFront()

front = (3 + 1) % 5 = 4

size = 4

Logical Deque:
5 -> 10 -> 20 -> 30

front = 4
rear = 2


STEP 8: deleteLast()

rear = (2 - 1 + 5) % 5 = 1

size = 3

Logical Deque:
5 -> 10 -> 20

front = 4
rear = 1

getFront() = 5
getRear() = 20


COMPLEXITY:

1. insertFront():
   Time: O(1)

2. insertLast():
   Time: O(1)

3. deleteFront():
   Time: O(1)

4. deleteLast():
   Time: O(1)

5. getFront():
   Time: O(1)

6. getRear():
   Time: O(1)

7. isEmpty():
   Time: O(1)

8. isFull():
   Time: O(1)

Space Complexity:
O(k)

Where k = Deque Capacity.

KEY CONCEPTS:

1. Deque means Double Ended Queue.

2. Insertion is possible from both ends.

3. Deletion is possible from both ends.

4. front points to the first valid element.

5. rear points to the last valid element.

6. size tracks the number of elements.

7. Front backward movement:
   (front - 1 + capacity) % capacity

8. Rear forward movement:
   (rear + 1) % capacity

9. Front forward movement:
   (front + 1) % capacity

10. Rear backward movement:
    (rear - 1 + capacity) % capacity

11. When the last element is deleted,
    reset front = 0 and rear = -1.

12. All deque operations take O(1) time.
*/
