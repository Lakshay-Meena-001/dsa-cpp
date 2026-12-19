
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Generate all binary strings of length n
void generateBinaryStrings(
    int n,
    string &current,
    vector<string> &result)
{
    // Base Case: A complete binary string is formed
    if (current.size() == n)
    {
        result.push_back(current);
        return;
    }

    // Choice 1: Append 0
    current.push_back('0');

    generateBinaryStrings(n, current, result);

    // Backtrack: Remove the previously added 0
    current.pop_back();

    // Choice 2: Append 1
    current.push_back('1');

    generateBinaryStrings(n, current, result);

    // Backtrack: Remove the previously added 1
    current.pop_back();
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

    generateBinaryStrings(n, current, result);

    cout << "\nAll Binary Strings:\n";

    for (const string &str : result)
    {
        if (str.empty())
            cout << "\"\"" << '\n';
        else
            cout << str << '\n';
    }

    cout << "\nTotal Strings: " << result.size() << '\n';

    return 0;
}
