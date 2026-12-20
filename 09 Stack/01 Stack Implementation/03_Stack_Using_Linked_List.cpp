/*
File Name: 03_Stack_Using_Linked_List.cpp

Question:
Implement a Stack data structure using a Singly Linked List.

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
1. Create a Node structure containing data and next.
2. Maintain a pointer top to the first node.
3. Initialize top = nullptr.
4. For push(), insert a new node at the beginning.
5. For pop(), delete the first node.
6. For peek(), access the data of the first node.
7. Maintain a counter to track the number of elements.
*/

#include <iostream>
using namespace std;

class Stack
{
private:
    // Node represents one element of the linked list.
    struct Node
    {
        int data;
        Node *next;

        // Initializes a new node.
        Node(int value)
        {
            data = value;
            next = nullptr;
        }
    };

    Node *top;
    int count;

public:
    // Constructor:
    // Initializes an empty stack.
    Stack()
    {
        top = nullptr;
        count = 0;
    }

    // Prevent shallow copying of the stack.
    // Each stack owns and deletes its nodes.
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    // Inserts an element at the top of the stack.
    bool push(int value)
    {
        // Create a new node.
        Node *newNode = new Node(value);

        // Link the new node to the current top.
        newNode->next = top;

        // Update top to the new node.
        top = newNode;

        // Update the number of elements.
        count++;

        return true;
    }

    // Removes the top element from the stack.
    // Stores the removed value in removedValue.
    bool pop(int &removedValue)
    {
        // Underflow Condition:
        // Cannot remove an element from an empty stack.
        if (isEmpty())
        {
            return false;
        }

        // Store the current top node temporarily.
        Node *temp = top;

        // Save the value before deleting the node.
        removedValue = temp->data;

        // Move top to the next node.
        top = top->next;

        // Delete the old top node.
        delete temp;

        // Update the number of elements.
        count--;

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

        // Read the data of the top node.
        topValue = top->data;

        return true;
    }

    // Checks whether the stack is empty.
    bool isEmpty() const
    {
        return top == nullptr;
    }

    // Returns the current number of elements.
    int size() const
    {
        return count;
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

        Node *current = top;

        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    // Destructor:
    // Releases all dynamically allocated nodes.
    ~Stack()
    {
        while (top != nullptr)
        {
            Node *temp = top;
            top = top->next;
            delete temp;
        }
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
THEORY: STACK USING LINKED LIST

1. Data Structure:

   Stack follows LIFO (Last In, First Out).

   The last inserted element is the first
   element to be removed.

2. Internal Implementation:

   Each linked list node contains:
   - data: Stores the element.
   - next: Stores the address of the next node.

   top points to the first node of the linked list.

3. Initial State:

   top = nullptr

   nullptr indicates that the stack is empty.

   count = 0

4. Push Operation:

   Steps:
   - Create a new node.
   - Set newNode->next = top.
   - Update top = newNode.
   - Increment count.

   The new node becomes the first node.

5. Pop Operation:

   Steps:
   - Check whether the stack is empty.
   - Store the current top node in temp.
   - Save temp->data.
   - Move top to top->next.
   - Delete the old top node.
   - Decrement count.

   Underflow Condition:
   top == nullptr

6. Peek Operation:

   - Access top->data.
   - Do not modify top.
   - Do not delete the node.
   - Return false if the stack is empty.

7. Empty Condition:

   top == nullptr

8. Size:

   count

   A separate counter is maintained and updated
   after every successful push and pop.

9. Memory Allocation:

   - Each push dynamically allocates a new node.
   - Each pop releases the removed node.
   - The destructor releases all remaining nodes.

10. Time Complexity:

    push()    = O(1)
    pop()     = O(1)
    peek()    = O(1)
    isEmpty() = O(1)
    size()    = O(1)
    display() = O(N)

11. Auxiliary Space:

    O(N)

    N = Number of elements stored.

12. Advantages:

    - No predefined fixed capacity.
    - Stack grows and shrinks dynamically.
    - Push and pop take O(1) time.
    - No unused fixed-size array capacity.

13. Limitations:

    - Extra memory is required for next pointers.
    - Dynamic memory allocation has overhead.
    - Nodes are not stored contiguously.
    - Memory allocation can fail.

14. Important Observations:

    - top is a pointer, not an array index.
    - Push inserts at the beginning.
    - Pop deletes from the beginning.
    - Both operations take O(1) time.
    - Deleting popped nodes prevents memory leaks.
    - A maintained count makes size() O(1).
    - Linked-list stack does not have a predefined
      isFull() condition like a fixed array stack.
    - Actual memory exhaustion can still occur.

15. Memory Management:

    - new allocates a node dynamically.
    - delete releases the removed node.
    - Destructor releases all remaining nodes.
    - Copying is disabled to prevent two Stack objects
      from owning and deleting the same linked nodes.

16. Interview Follow-ups:

    - Implement a stack using a singly linked list.
    - Why is insertion done at the beginning?
    - Why is deletion done at the beginning?
    - Why are push() and pop() O(1)?
    - What is the role of the top pointer?
    - Why do we need a destructor?
    - What is a memory leak?
    - Compare array, vector and linked-list stacks.
*/