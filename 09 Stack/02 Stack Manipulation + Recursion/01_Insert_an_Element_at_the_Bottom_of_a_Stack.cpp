
#include <iostream>
#include <stack>
using namespace std;

// Insert an element at the bottom of the stack
void insertAtBottom(stack<int> &st, int x)
{

    // Base Case: Stack empty means bottom reached
    if (st.empty())
    {
        st.push(x);
        return;
    }

    // Store and remove the top element
    int topElement = st.top();
    st.pop();

    // Recursively insert x at the bottom
    insertAtBottom(st, x);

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

    // Create stack
    stack<int> st;

    // Insert initial elements
    st.push(10);
    st.push(20);
    st.push(30);

    cout << "Original Stack: ";
    printStack(st);

    // Element to insert at bottom
    int x = 5;

    // Perform operation
    insertAtBottom(st, x);

    cout << "After Insertion: ";
    printStack(st);

    return 0;
}
