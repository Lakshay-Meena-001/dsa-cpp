#include <bits/stdc++.h>
using namespace std;

// Deletes the middle element of a stack.
// k represents the number of elements
// above the middle element.

void deleteMiddle(stack<int> &st, int k)
{
    // Base Case:
    // The current top is the middle element.
    if (k == 0)
    {
        st.pop();
        return;
    }

    // Save the current top element.
    int temp = st.top();

    // Remove the current top element.
    st.pop();

    // Recursively move towards the middle.
    deleteMiddle(st, k - 1);

    // Restore the removed element.
    st.push(temp);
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

    // Initial stack:
    // TOP -> 10, 20, 30, 40, 50

    st.push(50);
    st.push(40);
    st.push(30);
    st.push(20);
    st.push(10);

    cout << "Original Stack: ";
    displayStack(st);

    // Calculate middle index.
    int k = st.size() / 2;

    // Delete middle element.
    deleteMiddle(st, k);

    cout << "After Deletion: ";
    displayStack(st);

    return 0;
}

/*
THEORY:

Pattern:
Recursion + Positional Deletion + Unwinding.

Main Idea:
1. Calculate middle index.
2. Pop elements until middle is reached.
3. Delete the middle element.
4. Restore the remaining removed elements.

Base Case:
When k == 0, pop the current top.

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(n)

No additional explicit stack is used.
*/