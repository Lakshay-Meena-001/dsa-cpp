
#include <iostream>
#include <stack>
using namespace std;

// Insert an element while maintaining sorted order
// Assumption: Bottom = smallest, Top = largest
void insertSorted(stack<int> &st, int x)
{

    // Base case: correct insertion position found
    if (st.empty() || st.top() <= x)
    {
        st.push(x);
        return;
    }

    // Store and remove the current top element
    int topElement = st.top();
    st.pop();

    // Recursively find the correct position
    insertSorted(st, x);

    // Restore the removed element
    st.push(topElement);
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

    // Sorted stack:
    // TOP -> 50 40 30 20 10 <- BOTTOM
    st.push(10);
    st.push(20);
    st.push(30);
    st.push(40);
    st.push(50);

    cout << "Original Stack: ";
    printStack(st);

    int x = 35;

    // Insert while preserving sorted order
    insertSorted(st, x);

    cout << "After Insertion: ";
    printStack(st);

    return 0;
}
