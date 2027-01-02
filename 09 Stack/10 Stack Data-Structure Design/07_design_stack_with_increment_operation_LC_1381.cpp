
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE
// Directly update bottom k elements

class BruteCustomStack
{
private:
    vector<int> st;
    int maxSize;

public:
    BruteCustomStack(int maxSize)
    {
        this->maxSize = maxSize;
    }

    void push(int x)
    {
        if (st.size() < maxSize)
        {
            st.push_back(x);
        }
    }

    int pop()
    {
        if (st.empty())
        {
            return -1;
        }

        int result = st.back();
        st.pop_back();

        return result;
    }

    void increment(int k, int val)
    {
        int limit = min(k, (int)st.size());

        for (int i = 0; i < limit; i++)
        {
            st[i] += val;
        }
    }
};

// APPROACH 2: OPTIMAL
// Lazy Increment

class CustomStack
{
private:
    vector<int> st;
    vector<int> inc;
    int maxSize;

public:
    CustomStack(int maxSize)
    {
        this->maxSize = maxSize;
    }

    void push(int x)
    {

        if (st.size() == maxSize)
        {
            return;
        }

        st.push_back(x);

        // No pending increment for new element
        inc.push_back(0);
    }

    int pop()
    {

        if (st.empty())
        {
            return -1;
        }

        int idx = st.size() - 1;

        // Actual value includes pending increment
        int result = st[idx] + inc[idx];

        // Pass pending increment to lower element
        if (idx > 0)
        {
            inc[idx - 1] += inc[idx];
        }

        st.pop_back();
        inc.pop_back();

        return result;
    }

    void increment(int k, int val)
    {

        int idx = min(k, (int)st.size()) - 1;

        if (idx >= 0)
        {
            // Store increment lazily
            inc[idx] += val;
        }
    }
};

// DRIVER CODE

int main()
{

    cout << "Brute Force:\n";

    BruteCustomStack brute(5);

    brute.push(1);
    brute.push(2);
    brute.push(3);
    brute.increment(2, 100);

    cout << brute.pop() << endl;
    cout << brute.pop() << endl;
    cout << brute.pop() << endl;
    cout << brute.pop() << endl;

    cout << "\nOptimal:\n";

    CustomStack optimal(5);

    optimal.push(1);
    optimal.push(2);
    optimal.push(3);
    optimal.increment(2, 100);

    cout << optimal.pop() << endl;
    cout << optimal.pop() << endl;
    cout << optimal.pop() << endl;
    cout << optimal.pop() << endl;

    return 0;
}
