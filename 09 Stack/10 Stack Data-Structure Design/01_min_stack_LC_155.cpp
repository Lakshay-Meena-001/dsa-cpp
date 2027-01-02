
#include <bits/stdc++.h>
using namespace std;

class BruteMinStack
{
private:
    vector<int> st;

public:
    void push(int val)
    {
        st.push_back(val);
    }

    void pop()
    {
        if (st.empty())
        {
            return;
        }
        st.pop_back();
    }

    int top()
    {
        if (st.empty())
        {
            return -1;
        }
        return st.back();
    }

    int getMin()
    {
        if (st.empty())
        {
            return -1;
        }

        int mn = st[0];

        // Scan all elements to find minimum
        for (int x : st)
        {
            mn = min(mn, x);
        }

        return mn;
    }
};

// APPROACH 2: OPTIMAL
// Auxiliary Min Stack
// Store only new/equal minimum values

class MinStack
{
private:
    stack<int> st;
    stack<int> minSt;

public:
    void push(int val)
    {
        st.push(val);

        // Store only new or equal minimum
        if (minSt.empty() || val <= minSt.top())
        {
            minSt.push(val);
        }
    }

    void pop()
    {
        if (st.empty())
            return;

        // If removed value is current minimum,
        // remove it from auxiliary stack too.
        if (st.top() == minSt.top())
        {
            minSt.pop();
        }

        st.pop();
    }

    int top()
    {
        if (st.empty())
            return -1;
        return st.top();
    }

    int getMin()
    {
        if (minSt.empty())
            return -1;
        return minSt.top();
    }
};

// DRIVER CODE

int main()
{

    cout << "===== BRUTE FORCE =====\n";

    BruteMinStack brute;

    brute.push(5);
    brute.push(2);
    brute.push(2);
    brute.push(7);

    cout << "Top: " << brute.top() << "\n";
    cout << "Minimum: " << brute.getMin() << "\n";

    brute.pop();

    cout << "After pop, minimum: "
         << brute.getMin() << "\n";

    cout << "\n===== OPTIMAL =====\n";

    MinStack optimal;

    optimal.push(5);
    optimal.push(2);
    optimal.push(2);
    optimal.push(7);

    cout << "Top: " << optimal.top() << "\n";
    cout << "Minimum: " << optimal.getMin() << "\n";

    optimal.pop();

    cout << "After first pop, minimum: "
         << optimal.getMin() << "\n";

    optimal.pop();

    cout << "After second pop, minimum: "
         << optimal.getMin() << "\n";

    return 0;
}
