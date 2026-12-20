
#include <iostream>
#include <stack>
using namespace std;

// Delete the middle element of a stack
void deleteMiddle(stack<int> &st, int current, int middle)
{

    // Base case: reached the middle element
    if (current == middle)
    {
        st.pop();
        return;
    }

    // Store and remove the top element
    int topElement = st.top();
    st.pop();

    // Move recursively towards the middle
    deleteMiddle(st, current + 1, middle);

    // Restore the element during recursion return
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

    // Stack: TOP -> 50 40 30 20 10 <- BOTTOM
    st.push(10);
    st.push(20);
    st.push(30);
    st.push(40);
    st.push(50);

    cout << "Original Stack: ";
    printStack(st);

    if (!st.empty())
    {

        // Middle index using 0-based indexing
        int middle = st.size() / 2;

        deleteMiddle(st, 0, middle);
    }

    cout << "After Deletion: ";
    printStack(st);

    return 0;
}
