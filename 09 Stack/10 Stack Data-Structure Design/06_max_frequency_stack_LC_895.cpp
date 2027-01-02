
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE
// Vector + Frequency Counting

class BruteFreqStack
{
private:
    vector<int> data;

public:
    void push(int x)
    {
        data.push_back(x);
    }

    int pop()
    {
        if (data.empty())
        {
            throw runtime_error("Stack is empty");
        }

        // Step 1: Calculate frequencies
        unordered_map<int, int> freq;

        int maxFreq = 0;

        for (int x : data)
        {
            freq[x]++;
            maxFreq = max(maxFreq, freq[x]);
        }

        // Step 2: Find most recent element
        // having maximum frequency
        for (int i = (int)data.size() - 1; i >= 0; i--)
        {

            int x = data[i];

            if (freq[x] == maxFreq)
            {
                data.erase(data.begin() + i);
                return x;
            }
        }

        return -1;
    }
};

// APPROACH 2: OPTIMAL
// Frequency Map + Group of Stacks

class FreqStack
{
private:
    // Current frequency of each element
    unordered_map<int, int> freq;

    // Stack of elements grouped by frequency
    unordered_map<int, stack<int>> group;

    // Current maximum frequency
    int maxFreq = 0;

public:
    void push(int x)
    {

        // Increase frequency
        int f = ++freq[x];

        // Put element in its new frequency group
        group[f].push(x);

        // Update maximum frequency
        maxFreq = max(maxFreq, f);
    }

    int pop()
    {

        if (maxFreq == 0)
        {
            throw runtime_error("Stack is empty");
        }

        // Get most recent element
        // from the maximum frequency group
        int x = group[maxFreq].top();

        group[maxFreq].pop();

        // Decrease its current frequency
        freq[x]--;

        // If this frequency group becomes empty,
        // maximum frequency decreases
        if (group[maxFreq].empty())
        {
            maxFreq--;
        }

        return x;
    }
};

// DRIVER CODE

int main()
{

    cout << "Brute Force:\n";

    BruteFreqStack brute;

    brute.push(5);
    brute.push(7);
    brute.push(5);
    brute.push(7);
    brute.push(4);
    brute.push(5);

    cout << brute.pop() << endl;
    cout << brute.pop() << endl;
    cout << brute.pop() << endl;

    cout << "\nOptimal:\n";

    FreqStack optimal;

    optimal.push(5);
    optimal.push(7);
    optimal.push(5);
    optimal.push(7);
    optimal.push(4);
    optimal.push(5);

    cout << optimal.pop() << endl;
    cout << optimal.pop() << endl;
    cout << optimal.pop() << endl;

    return 0;
}
