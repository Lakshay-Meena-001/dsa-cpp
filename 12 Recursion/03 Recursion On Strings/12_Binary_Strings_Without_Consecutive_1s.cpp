
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Generate binary strings without consecutive 1s
void generateValidBinaryStrings(int n, string &current, bool previousWasOne, vector<string> &result)
{
    // Base Case: A complete valid string is generated
    if (current.size() == n)
    {
        result.push_back(current);
        return;
    }

    // Choice 1: Append 0
    // 0 is always allowed
    current.push_back('0');

    generateValidBinaryStrings(
        n,
        current,
        false,
        result);

    // Backtrack: Remove the previously added 0
    current.pop_back();

    // Choice 2: Append 1
    // 1 is allowed only when previous character was not 1
    if (!previousWasOne)
    {
        current.push_back('1');

        generateValidBinaryStrings(
            n,
            current,
            true,
            result);

        // Backtrack: Remove the previously added 1
        current.pop_back();
    }
}

int main()
{
    int n;

    cout << "Enter length of binary strings: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Invalid input\n";
        return 0;
    }

    string current = "";
    vector<string> result;

    // Initially, no previous character is 1
    generateValidBinaryStrings(
        n,
        current,
        false,
        result);

    cout << "\nValid Binary Strings:\n";

    for (const string &str : result)
    {
        if (str.empty())
            cout << "\"\"" << '\n';
        else
            cout << str << '\n';
    }

    cout << "\nTotal Valid Strings: "
         << result.size() << '\n';

    return 0;
}

/*
THEORY

Pattern Used:
Branching Recursion + Backtracking + Constraint Checking

Dry Run:
Input: n = 3

Starting state:
current = ""
previousWasOne = false

Valid strings:
000
001
010
100
101

Call Flow:
At every position:
1. Append 0 and recurse.
2. Backtrack.
3. Append 1 only if previousWasOne is false.
4. Recurse and backtrack.

Return Journey:
Every recursive call restores current using pop_back().
This allows the next available branch to be explored
without disturbing the previous state.

Time Complexity:
Let F(n) be the number of valid binary strings.

F(n) = F(n - 1) + F(n - 2)

F(n) = Fibonacci(n + 2)

There are F(n) complete strings.
Each string has n characters.

Total time = O(n * F(n + 2))
           = O(n * 1.618^n)

Auxiliary Space Complexity:
O(n) recursion stack + temporary string.

Output Space:
O(n * F(n + 2))

Important Observations:
1. Zero is always a valid choice.
2. One is allowed only if the previous character was zero
   or there is no previous character.
3. Invalid strings are pruned before generating them.
4. Backtracking restores the shared string state.
*/
