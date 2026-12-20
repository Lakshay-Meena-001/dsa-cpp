/*
File Name: 02_Stack_Using_Vector.cpp

Question:
Implement a Stack data structure using a dynamic array (vector).

The Stack must support:

1. push(value): Insert an element at the top.
2. pop(): Remove and return the top element.
3. peek(): Return the top element without removing it.
4. isEmpty(): Check whether the stack is empty.
5. size(): Return the number of elements.
6. display(): Display elements from top to bottom.

Input:
Operations:
push(10)
push(20)
push(30)
peek()
pop()

Output:
Stack (Top to Bottom): 30 20 10
Top Element: 30
Removed Element: 30
Stack (Top to Bottom): 20 10
Stack Size: 2
Is Stack Empty? No

Approach:
1. Use vector<int> to store stack elements.
2. Use push_back() to insert an element.
3. Use back() to access the top element.
4. Use pop_back() to remove the top element.
5. Use empty() to check whether the stack is empty.
6. Use size() to get the number of elements.
*/

#include <iostream>
#include <vector>
using namespace std;

class Stack
{
private:
    vector<int> arr;

public:
    // Inserts an element at the top of the stack.
    void push(int value)
    {
        // Insert the element at the end of the vector.
        arr.push_back(value);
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
        removedValue = arr.back();

        // Remove the last element from the vector.
        arr.pop_back();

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

        // Access the last element of the vector.
        topValue = arr.back();

        return true;
    }

    // Checks whether the stack is empty.
    bool isEmpty() const
    {
        return arr.empty();
    }

    // Returns the current number of elements.
    int size() const
    {
        return arr.size();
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

        for (int i = arr.size() - 1; i >= 0; i--)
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
    st.push(10);
    st.push(20);
    st.push(30);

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

    return 0;
}

/*
THEORY: STACK USING DYNAMIC ARRAY (VECTOR)

1. Data Structure:

   Stack follows LIFO (Last In, First Out).

   The last inserted element is the first
   element to be removed.

2. Internal Implementation:

   - vector<int> stores the stack elements.
   - The last vector element represents the stack top.
   - Vector manages its storage dynamically.

3. Initial State:

   arr is an empty vector.

   arr.size() = 0

4. Push Operation:

   Statement:
   arr.push_back(value);

   - Inserts an element at the end of the vector.
   - The newly inserted element becomes the stack top.
   - Vector grows its storage when required.

5. Pop Operation:

   Steps:
   - Check whether the stack is empty.
   - Store arr.back() in the output parameter.
   - Call arr.pop_back().

   Underflow Condition:
   arr.empty() == true

6. Peek Operation:

   Statement:
   arr.back();

   - Returns the last element.
   - Does not remove the element.
   - Must check whether the vector is empty first.

7. Empty Condition:

   arr.empty() == true

8. Size:

   arr.size()

   Returns the current number of elements.

9. Size vs Capacity:

   size():
   Number of elements currently stored.

   capacity():
   Number of elements that can be stored
   in currently allocated storage without reallocation.

10. Dynamic Resizing:

    - Vector manages memory automatically.
    - When existing capacity is insufficient,
      vector allocates larger storage.
    - Existing elements are transferred to
      the new storage.
    - The old storage is released.

11. Time Complexity:

    push()    = Amortized O(1)
    pop()     = O(1)
    peek()    = O(1)
    isEmpty() = O(1)
    size()    = O(1)
    display() = O(N)

12. Push Complexity:

    Average / Amortized:
    O(1)

    Worst Case:
    O(N), when reallocation and element transfer
    are required.

13. Auxiliary Space:

    O(N)

    N = Number of elements stored.

14. Advantages:

    - Dynamic storage management.
    - No need to specify a fixed capacity.
    - Automatic resizing.
    - Constant-time access to the top element.
    - No manual top index management.

15. Limitations:

    - Reallocation can occasionally make push()
      an O(N) operation.
    - Vector may allocate more capacity than
      the current number of elements.
    - Storage growth can involve copying or
      moving existing elements.

16. Important Observations:

    - Vector's last element acts as stack top.
    - push_back() inserts at the end.
    - pop_back() removes from the end.
    - back() accesses the last element.
    - pop_back() does not return the removed value.
    - Always check empty() before back() or pop_back().
    - Vector manages capacity automatically.
    - This implementation does not need a separate
      top variable.

17. Interview Follow-ups:

    - Implement a stack using vector.
    - Explain push_back() and pop_back().
    - Explain size() vs capacity().
    - What is vector reallocation?
    - Why is vector push_back() amortized O(1)?
    - What is the worst-case complexity of push_back()?
    - Compare fixed array and vector-based stacks.
*/