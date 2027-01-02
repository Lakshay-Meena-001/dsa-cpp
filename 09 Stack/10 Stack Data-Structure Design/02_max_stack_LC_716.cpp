
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE
// Vector used as a Stack

class BruteMaxStack
{
private:
    vector<int> st;

public:
    void push(int x)
    {
        st.push_back(x);
    }

    int pop()
    {
        if (st.empty())
            return -1;

        int x = st.back();
        st.pop_back();

        return x;
    }

    int top()
    {
        if (st.empty())
            return -1;
        return st.back();
    }

    int peekMax()
    {
        if (st.empty())
            return -1;

        return *max_element(st.begin(), st.end());
    }

    int popMax()
    {
        if (st.empty())
            return -1;

        int mx = peekMax();

        // Search from top to bottom.
        // Remove the first maximum found.
        for (auto it = st.rbegin(); it != st.rend(); ++it)
        {
            if (*it == mx)
            {
                st.erase(prev(it.base()));
                break;
            }
        }

        return mx;
    }
};

// APPROACH 2: OPTIMAL
// Doubly Linked List + Ordered Map

class MaxStack
{
private:
    list<int> dll;

    // value -> list iterators of its occurrences
    map<int, vector<list<int>::iterator>> mp;

public:
    void push(int x)
    {
        // Insert at the top of Stack
        dll.push_back(x);

        // Store iterator of this new node
        auto it = prev(dll.end());
        mp[x].push_back(it);
    }

    int pop()
    {
        if (dll.empty())
            return -1;

        // Top node
        auto it = prev(dll.end());
        int x = *it;

        // Remove its iterator from map
        mp[x].pop_back();

        if (mp[x].empty())
        {
            mp.erase(x);
        }

        // Remove node from linked list
        dll.erase(it);

        return x;
    }

    int top()
    {
        if (dll.empty())
            return -1;

        return dll.back();
    }

    int peekMax()
    {
        if (mp.empty())
            return -1;

        // Largest key in ordered map
        return mp.rbegin()->first;
    }

    int popMax()
    {
        if (mp.empty())
            return -1;

        // Find maximum value
        auto mapIt = prev(mp.end());
        int mx = mapIt->first;

        // Latest occurrence of maximum
        auto nodeIt = mapIt->second.back();

        // Remove that iterator from map
        mapIt->second.pop_back();

        if (mapIt->second.empty())
        {
            mp.erase(mapIt);
        }

        // Delete exact node in O(1)
        dll.erase(nodeIt);

        return mx;
    }
};

// ==========================================
// DRIVER CODE
// ==========================================

int main()
{

    cout << "===== BRUTE FORCE =====\n";

    BruteMaxStack brute;

    brute.push(5);
    brute.push(1);
    brute.push(5);

    cout << "Top: " << brute.top() << "\n";
    cout << "Maximum: " << brute.peekMax() << "\n";

    cout << "Removed maximum: "
         << brute.popMax() << "\n";

    cout << "Top after popMax: "
         << brute.top() << "\n";

    cout << "\n===== OPTIMAL =====\n";

    MaxStack optimal;

    optimal.push(5);
    optimal.push(1);
    optimal.push(5);

    cout << "Top: " << optimal.top() << "\n";
    cout << "Maximum: " << optimal.peekMax() << "\n";

    cout << "Removed maximum: "
         << optimal.popMax() << "\n";

    cout << "Top after popMax: "
         << optimal.top() << "\n";

    cout << "Maximum after popMax: "
         << optimal.peekMax() << "\n";

    return 0;
}
