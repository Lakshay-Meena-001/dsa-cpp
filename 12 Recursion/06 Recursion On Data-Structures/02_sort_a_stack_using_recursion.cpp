#include <bits/stdc++.h>
using namespace std;

// Helper Function:
// Inserts x into its correct position
// in an already sorted stack.
// Smallest element remains at the TOP.

void insertSorted(stack<int> &st, int x)
{
    // Base Case 1:
    // If stack is empty, insert x.
    if (st.empty())
    {
        st.push(x);
        return;
    }

    // Base Case 2:
    // Correct position found.
    if (x <= st.top())
    {
        st.push(x);
        return;
    }

    // Save current top.
    int temp = st.top();

    // Remove current top.
    st.pop();

    // Recursively find the correct position.
    insertSorted(st, x);

    // Restore the removed element.
    st.push(temp);
}

// Main Recursive Function:
// Sorts the complete stack.

void sortStack(stack<int> &st)
{
    // Base Case:
    // An empty stack is already sorted.
    if (st.empty())
        return;

    // Save the current top.
    int temp = st.top();

    // Remove the current top.
    st.pop();

    // Sort the remaining stack.
    sortStack(st);

    // Insert the removed element
    // into its correct sorted position.
    insertSorted(st, temp);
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

    // Input stack:
    // TOP -> 3, 1, 4, 2

    st.push(2);
    st.push(4);
    st.push(1);
    st.push(3);

    cout << "Original Stack: ";
    displayStack(st);

    sortStack(st);

    cout << "Sorted Stack: ";
    displayStack(st);

    return 0;
}

/*
THEORY:

Pattern:
Recursion + Unwinding + Sorted Insertion.

Main Idea:
1. Remove the top element.
2. Recursively sort the remaining stack.
3. Insert the removed element at its
   correct position in the sorted stack.

Base Case:
Empty stack is already sorted.

Helper Function:
insertSorted() inserts an element into
an already sorted stack.

Time Complexity:
O(n^2)

Auxiliary Space Complexity:
O(n)

No additional explicit stack is used.
*/