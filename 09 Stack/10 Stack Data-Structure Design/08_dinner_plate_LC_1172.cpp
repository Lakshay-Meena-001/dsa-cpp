
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE

class DinnerPlatesBrute
{
private:
    int capacity;
    vector<vector<int>> stacks;

public:
    DinnerPlatesBrute(int cap)
    {
        capacity = cap;
    }

    void push(int val)
    {
        // Find leftmost stack having space
        for (int i = 0; i < (int)stacks.size(); i++)
        {
            if ((int)stacks[i].size() < capacity)
            {
                stacks[i].push_back(val);
                return;
            }
        }

        // No available stack: create a new one
        stacks.push_back({val});
    }

    int pop()
    {
        // Find rightmost non-empty stack
        for (int i = (int)stacks.size() - 1; i >= 0; i--)
        {
            if (!stacks[i].empty())
            {
                int value = stacks[i].back();
                stacks[i].pop_back();
                return value;
            }
        }

        return -1;
    }

    int popAtStack(int index)
    {
        if (index < 0 || index >= (int)stacks.size())
        {
            return -1;
        }

        if (stacks[index].empty())
        {
            return -1;
        }

        int value = stacks[index].back();
        stacks[index].pop_back();

        return value;
    }
};

// APPROACH 2: OPTIMAL USING TWO SETS

class DinnerPlatesOptimal
{
private:
    int capacity;

    vector<vector<int>> stacks;

    // Indices of stacks that are NOT full
    set<int> available;

    // Indices of stacks that are NOT empty
    set<int> nonEmpty;

public:
    DinnerPlatesOptimal(int cap)
    {
        capacity = cap;
    }

    void push(int val)
    {

        // If no stack has space, create a new stack
        if (available.empty())
        {
            int newIndex = stacks.size();

            stacks.push_back({});

            available.insert(newIndex);
        }

        // Leftmost stack having available space
        int index = *available.begin();

        stacks[index].push_back(val);

        // If it becomes full, remove from available
        if ((int)stacks[index].size() == capacity)
        {
            available.erase(index);
        }

        // This stack is now non-empty
        nonEmpty.insert(index);
    }

    int pop()
    {

        // No non-empty stack exists
        if (nonEmpty.empty())
        {
            return -1;
        }

        // Rightmost non-empty stack
        int index = *nonEmpty.rbegin();

        bool wasFull =
            ((int)stacks[index].size() == capacity);

        int value = stacks[index].back();

        stacks[index].pop_back();

        // If it was full, now it has space
        if (wasFull)
        {
            available.insert(index);
        }

        // If it becomes empty, remove from nonEmpty
        if (stacks[index].empty())
        {
            nonEmpty.erase(index);
        }

        return value;
    }

    int popAtStack(int index)
    {

        // Invalid index
        if (index < 0 || index >= (int)stacks.size())
        {
            return -1;
        }

        // Empty stack
        if (stacks[index].empty())
        {
            return -1;
        }

        bool wasFull =
            ((int)stacks[index].size() == capacity);

        int value = stacks[index].back();

        stacks[index].pop_back();

        // It now has available space
        if (wasFull)
        {
            available.insert(index);
        }

        // Remove index if stack becomes empty
        if (stacks[index].empty())
        {
            nonEmpty.erase(index);
        }

        return value;
    }
};

// MAIN FUNCTION

int main()
{

    cout << "----- BRUTE FORCE -----\n";

    DinnerPlatesBrute brute(2);

    brute.push(1);
    brute.push(2);
    brute.push(3);
    brute.push(4);
    brute.push(5);

    cout << brute.popAtStack(0) << endl; // 2

    brute.push(20);

    cout << brute.popAtStack(0) << endl; // 20
    cout << brute.pop() << endl;         // 5
    cout << brute.pop() << endl;         // 4
    cout << brute.pop() << endl;         // 3
    cout << brute.pop() << endl;         // 1
    cout << brute.pop() << endl;         // -1

    cout << "\n----- OPTIMAL -----\n";

    DinnerPlatesOptimal optimal(2);

    optimal.push(1);
    optimal.push(2);
    optimal.push(3);
    optimal.push(4);
    optimal.push(5);

    cout << optimal.popAtStack(0) << endl; // 2

    optimal.push(20);

    cout << optimal.popAtStack(0) << endl; // 20
    cout << optimal.pop() << endl;         // 5
    cout << optimal.pop() << endl;         // 4
    cout << optimal.pop() << endl;         // 3
    cout << optimal.pop() << endl;         // 1
    cout << optimal.pop() << endl;         // -1

    return 0;
}
