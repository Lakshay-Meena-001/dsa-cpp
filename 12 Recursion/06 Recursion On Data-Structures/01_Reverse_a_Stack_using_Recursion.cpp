#include <bits/stdc++.h>
using namespace std;

// Helper Function:
// Inserts an element at the bottom of the stack.
void insertAtBottom(stack<int> &st, int x)
{
    // Base Case:
    // If stack is empty, insert x.
    if (st.empty())
    {
        st.push(x);
        return;
    }

    // Save the current top element.
    int temp = st.top();

    // Remove the current top element.
    st.pop();

    // Recursively reach the bottom.
    insertAtBottom(st, x);

    // Restore the removed element.
    st.push(temp);
}

// Main Recursive Function:
// Reverses the stack using recursion.
void reverseStack(stack<int> &st)
{
    // Base Case:
    // An empty stack is already reversed.
    if (st.empty())
        return;

    // Save the current top element.
    int temp = st.top();

    // Remove the current top element.
    st.pop();

    // Reverse the remaining stack.
    reverseStack(st);

    // Insert the removed element at the bottom.
    insertAtBottom(st, temp);
}

// Utility Function:
// Displays stack from top to bottom.
void displayStack(stack<int> st)
{
    while (!st.empty())
    {
        cout << st.top() << " ";
        st.pop();
    }

    cout << endl;
}

int main()
{
    stack<int> st;

    // Insert elements.
    st.push(1);
    st.push(2);
    st.push(3);
    st.push(4);

    cout << "Original Stack: ";
    displayStack(st);

    // Reverse the stack.
    reverseStack(st);

    cout << "Reversed Stack: ";
    displayStack(st);

    return 0;
}

/*
THEORY:

Pattern:
Recursion + Unwinding + Insert at Bottom.

Main Idea:
1. Remove the top element.
2. Recursively reverse the remaining stack.
3. Insert the removed element at the bottom.

Base Case:
If the stack is empty, return.

Helper Function:
insertAtBottom() places an element beneath
all existing stack elements.

Time Complexity:
O(n^2)

Auxiliary Space Complexity:
O(n)

Important:
No additional explicit stack is used.
The implicit recursion call stack is used.
*/