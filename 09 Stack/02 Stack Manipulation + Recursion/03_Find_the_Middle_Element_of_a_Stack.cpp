
#include <iostream>
#include <stack>
using namespace std;

// Find middle element without modifying original stack
int findMiddle(stack<int> &st, int current, int middle)
{
    // Base case: reached the middle element
    if (current == middle)
    {
        int middleElement = st.top();
        return middleElement;
    }

    // Store and remove current top element
    int topElement = st.top();
    st.pop();

    // Recursively find the middle
    int answer = findMiddle(st, current + 1, middle);

    // Restore the removed element
    st.push(topElement);

    return answer;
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

    int middleElement = -1;

    if (!st.empty())
    {

        int middle = st.size() / 2;

        middleElement = findMiddle(st, 0, middle);

        cout << "Middle Element: " << middleElement << endl;
    }
    else
    {
        cout << "Stack is empty." << endl;
    }

    cout << "Stack After Finding Middle: ";
    printStack(st);

    return 0;
}
