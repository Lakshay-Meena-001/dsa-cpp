
#include <iostream>
#include <stack>
using namespace std;

// Insert an element at the bottom of the stack
void insertAtBottom(stack<int> &st, int x)
{

    // Base case: bottom reached
    if (st.empty())
    {
        st.push(x);
        return;
    }

    // Store and remove top element
    int topElement = st.top();
    st.pop();

    // Recursively reach the bottom
    insertAtBottom(st, x);

    // Restore removed element
    st.push(topElement);
}

// Reverse stack using recursion
void reverseStack(stack<int> &st)
{

    // Base case: empty stack
    if (st.empty())
    {
        return;
    }

    // Store and remove current top
    int topElement = st.top();
    st.pop();

    // Reverse the remaining stack
    reverseStack(st);

    // Insert removed element at the bottom
    insertAtBottom(st, topElement);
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

    // Original stack: TOP -> 40 30 20 10
    st.push(10);
    st.push(20);
    st.push(30);
    st.push(40);

    cout << "Original Stack: ";
    printStack(st);

    // Reverse the stack
    reverseStack(st);

    cout << "Reversed Stack: ";
    printStack(st);

    return 0;
}
