
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE
// Two stacks, reverse on every pop/peek

class BruteQueue
{
private:
    stack<int> s1, s2;

public:
    void push(int x)
    {
        s1.push(x);
    }

    int pop()
    {
        if (s1.empty())
            return -1;

        // Transfer all elements to s2
        while (!s1.empty())
        {
            s2.push(s1.top());
            s1.pop();
        }

        // Oldest element is now on top
        int result = s2.top();
        s2.pop();

        // Restore remaining elements
        while (!s2.empty())
        {
            s1.push(s2.top());
            s2.pop();
        }

        return result;
    }

    int peek()
    {
        if (s1.empty())
            return -1;

        // Transfer all elements to s2
        while (!s1.empty())
        {
            s2.push(s1.top());
            s1.pop();
        }

        int result = s2.top();

        // Restore all elements
        while (!s2.empty())
        {
            s1.push(s2.top());
            s2.pop();
        }

        return result;
    }

    bool empty()
    {
        return s1.empty();
    }
};

// APPROACH 2: OPTIMAL
// Lazy transfer using two stacks

class MyQueue
{
private:
    stack<int> s1; // Incoming
    stack<int> s2; // Outgoing

    void transfer()
    {
        // Transfer only when s2 is empty
        if (s2.empty())
        {
            while (!s1.empty())
            {
                s2.push(s1.top());
                s1.pop();
            }
        }
    }

public:
    void push(int x)
    {
        s1.push(x);
    }

    int pop()
    {
        transfer();

        if (s2.empty())
            return -1;

        int result = s2.top();
        s2.pop();

        return result;
    }

    int peek()
    {
        transfer();

        if (s2.empty())
            return -1;

        return s2.top();
    }

    bool empty()
    {
        return s1.empty() && s2.empty();
    }
};

// DRIVER CODE

int main()
{

    cout << "===== BRUTE FORCE =====\n";

    BruteQueue brute;

    brute.push(10);
    brute.push(20);
    brute.push(30);

    cout << "Front: " << brute.peek() << "\n";
    cout << "Removed: " << brute.pop() << "\n";
    cout << "Front after pop: " << brute.peek() << "\n";

    cout << "\n===== OPTIMAL =====\n";

    MyQueue q;

    q.push(10);
    q.push(20);
    q.push(30);

    cout << "Front: " << q.peek() << "\n";
    cout << "Removed: " << q.pop() << "\n";

    q.push(40);

    cout << "Removed: " << q.pop() << "\n";
    cout << "Removed: " << q.pop() << "\n";

    cout << "Front: " << q.peek() << "\n";
    cout << "Is Empty: " << (q.empty() ? "true" : "false") << "\n";

    return 0;
}
