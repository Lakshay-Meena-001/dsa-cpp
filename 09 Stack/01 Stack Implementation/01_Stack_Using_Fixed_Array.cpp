/*
File Name: 01_Stack_Using_Array.cpp

Question:
Implement a Stack data structure using a fixed-size array.

The Stack must support:

1. push(value): Insert an element.
2. pop(): Remove and return the top element.
3. peek(): Return the top element without removing it.
4. isEmpty(): Check whether the stack is empty.
5. isFull(): Check whether the stack is full.
6. size(): Return the number of elements.
7. display(): Display elements from top to bottom.

Approach:
1. Use a fixed-size array to store elements.
2. Maintain an integer variable top.
3. Initialize top = -1.
4. Check overflow before inserting an element.
5. Check underflow before removing or accessing an element.
6. Update top after every push and pop operation.
*/

#include <iostream>
using namespace std;

class Stack
{
private:
    static const int CAPACITY = 5;

    int arr[CAPACITY];
    int top;

public:
    // Constructor:
    // Initializes an empty stack.
    Stack()
    {
        top = -1;
    }

    // Inserts an element at the top of the stack.
    bool push(int value)
    {
        // Overflow Condition:
        // Stack cannot accept more elements when full.
        if (isFull())
        {
            return false;
        }

        // Move top to the next available index.
        top++;

        // Insert the element at the top position.
        arr[top] = value;

        return true;
    }

    // Removes the top element from the stack.
    // Stores the removed element in removedValue.
    bool pop(int &removedValue)
    {
        // Underflow Condition:
        // Cannot remove an element from an empty stack.
        if (isEmpty())
        {
            return false;
        }

        // Store the current top element.
        removedValue = arr[top];

        // Move top one position backward.
        top--;

        return true;
    }

    // Returns the top element without removing it.
    bool peek(int &topValue) const
    {
        // Check whether the stack is empty.
        if (isEmpty())
        {
            return false;
        }

        // Read the top element.
        topValue = arr[top];

        return true;
    }

    // Checks whether the stack is empty.
    bool isEmpty() const
    {
        return top == -1;
    }

    // Checks whether the stack is full.
    bool isFull() const
    {
        return top == CAPACITY - 1;
    }

    // Returns the current number of elements.
    int size() const
    {
        return top + 1;
    }

    // Displays elements from top to bottom.
    void display() const
    {
        if (isEmpty())
        {
            cout << "Stack is Empty." << endl;
            return;
        }

        cout << "Stack (Top to Bottom): ";

        for (int i = top; i >= 0; i--)
        {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

int main()
{
    // Create an empty stack.
    Stack st;

    // Push elements into the stack.
    if (!st.push(10))
        cout << "Stack Overflow!" << endl;

    if (!st.push(20))
        cout << "Stack Overflow!" << endl;

    if (!st.push(30))
        cout << "Stack Overflow!" << endl;

    st.display();

    // Peek:
    // Read the top element without removing it.
    int topValue;

    if (st.peek(topValue))
    {
        cout << "Top Element: " << topValue << endl;
    }
    else
    {
        cout << "Stack is Empty!" << endl;
    }

    // Pop:
    // Remove the top element.
    int removedValue;

    if (st.pop(removedValue))
    {
        cout << "Removed Element: " << removedValue << endl;
    }
    else
    {
        cout << "Stack Underflow!" << endl;
    }

    st.display();

    // Display current stack information.
    cout << "Stack Size: " << st.size() << endl;
    cout << "Is Stack Empty? " << (st.isEmpty() ? "Yes" : "No") << endl;
    cout << "Is Stack Full? " << (st.isFull() ? "Yes" : "No") << endl;

    return 0;
}

/*
THEORY: STACK USING FIXED ARRAY

1. Data Structure:

   Stack follows LIFO (Last In, First Out).

   The last inserted element is the first
   element to be removed.

2. Internal Implementation:

   - arr[] stores stack elements.
   - CAPACITY defines the maximum capacity.
   - top stores the index of the current top element.

3. Initial State:

   top = -1

   -1 indicates that the stack is empty.

4. Push Operation:

   Steps:
   - Check whether the stack is full.
   - Increment top.
   - Insert the value at arr[top].

   Overflow Condition:
   top == CAPACITY - 1

5. Pop Operation:

   Steps:
   - Check whether the stack is empty.
   - Store arr[top] in the output parameter.
   - Decrement top.

   Underflow Condition:
   top == -1

6. Peek Operation:

   - Read arr[top].
   - Do not modify top.
   - Return false if the stack is empty.

7. Empty Condition:

   top == -1

8. Full Condition:

   top == CAPACITY - 1

9. Size:

   size = top + 1

10. Stack Invariant:

    -1 <= top < CAPACITY

    Valid elements occupy:
    arr[0] to arr[top].

11. Time Complexity:

    push()    = O(1)
    pop()     = O(1)
    peek()    = O(1)
    isEmpty() = O(1)
    isFull()  = O(1)
    size()    = O(1)
    display() = O(N)

12. Auxiliary Space:

    O(CAPACITY)

13. Advantages:

    - Simple implementation.
    - Constant-time push and pop.
    - Contiguous memory allocation.
    - No per-element dynamic allocation.

14. Limitations:

    - Fixed capacity.
    - Overflow occurs when the stack is full.
    - Unused allocated memory may be wasted.

15. Important Observations:

    - top represents an index, not the number of elements.
    - pop() logically removes an element by decrementing top.
    - Old values may physically remain in the array.
    - peek() reads without removing.
    - Always check empty/full conditions before
      accessing the array.

16. Interview Follow-ups:

    - Why does top start at -1?
    - Explain overflow and underflow.
    - Implement push(), pop() and peek().
    - Why is each operation O(1)?
    - Compare array-based and linked-list stacks.
    - Implement two stacks in one array.
*/