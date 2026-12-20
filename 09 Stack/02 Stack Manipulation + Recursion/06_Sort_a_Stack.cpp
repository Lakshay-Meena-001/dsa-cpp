
#include <iostream>
#include <stack>
using namespace std;

// Insert an element into an ascending stack
// Bottom = smallest, Top = largest
void insertSorted(stack<int> &st, int x)
{

    // Correct position found
    if (st.empty() || st.top() <= x)
    {
        st.push(x);
        return;
    }

    // Temporarily remove top element
    int topElement = st.top();
    st.pop();

    // Find correct insertion position
    insertSorted(st, x);

    // Restore removed element
    st.push(topElement);
}

// Sort stack using recursion
void sortStack(stack<int> &st)
{

    // Base case
    if (st.empty())
    {
        return;
    }

    // Store and remove current top
    int topElement = st.top();
    st.pop();

    // Sort remaining stack
    sortStack(st);

    // Insert removed element in sorted position
    insertSorted(st, topElement);
}

// Print stack from top to bottom
void printStack(stack<int> st)
{

    cout << "TOP -> ";

    while (!st.empty())
    {
        cout << st.top() << " ";
        st.pop();
    }

    cout << "<- BOTTOM" << endl;
}

int main()
{

    stack<int> st;

    // Insert unsorted elements
    st.push(20);
    st.push(40);
    st.push(10);
    st.push(30);

    cout << "Original Stack: ";
    printStack(st);

    // Sort the stack
    sortStack(st);

    cout << "Sorted Stack: ";
    printStack(st);

    return 0;
}
