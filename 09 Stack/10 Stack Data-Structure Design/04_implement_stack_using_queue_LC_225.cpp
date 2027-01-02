
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: TWO QUEUES
// Costly Pop and Top

class StackUsingTwoQueues
{
private:
    queue<int> q1, q2;

public:
    void push(int x)
    {
        q1.push(x);
    }

    int pop()
    {
        if (q1.empty())
        {
            throw runtime_error("Stack is empty");
        }

        // Transfer n-1 elements
        while (q1.size() > 1)
        {
            q2.push(q1.front());
            q1.pop();
        }

        // Last element is stack top
        int result = q1.front();
        q1.pop();

        // Restore remaining elements
        swap(q1, q2);

        return result;
    }

    int top()
    {
        if (q1.empty())
        {
            throw runtime_error("Stack is empty");
        }

        while (q1.size() > 1)
        {
            q2.push(q1.front());
            q1.pop();
        }

        int result = q1.front();

        // Restore the top element too
        q2.push(q1.front());
        q1.pop();

        swap(q1, q2);

        return result;
    }

    bool empty()
    {
        return q1.empty();
    }
};

// APPROACH 2: ONE QUEUE
// Costly Push

class StackUsingOneQueue
{
private:
    queue<int> q;

public:
    void push(int x)
    {
        q.push(x);

        // Rotate old elements behind new element
        int n = q.size();

        for (int i = 0; i < n - 1; i++)
        {
            q.push(q.front());
            q.pop();
        }
    }

    int pop()
    {
        if (q.empty())
        {
            throw runtime_error("Stack is empty");
        }

        int result = q.front();
        q.pop();

        return result;
    }

    int top()
    {
        if (q.empty())
        {
            throw runtime_error("Stack is empty");
        }

        return q.front();
    }

    bool empty()
    {
        return q.empty();
    }
};

// DRIVER CODE

int main()
{

    cout << "Two Queues Approach:\n";

    StackUsingTwoQueues s1;

    s1.push(10);
    s1.push(20);
    s1.push(30);

    cout << "Top: " << s1.top() << endl;
    cout << "Pop: " << s1.pop() << endl;
    cout << "Top: " << s1.top() << endl;

    cout << "\nOne Queue Approach:\n";

    StackUsingOneQueue s2;

    s2.push(10);
    s2.push(20);
    s2.push(30);

    cout << "Top: " << s2.top() << endl;
    cout << "Pop: " << s2.pop() << endl;
    cout << "Top: " << s2.top() << endl;

    return 0;
}
