
#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
Problem:
35_Baseball_Game_LC_682.cpp

Pattern:
Stack Simulation

Approach:
1. Maintain a stack of valid scores.
2. "C" removes the last valid score.
3. "D" adds double of the last valid score.
4. "+" adds the sum of the last two valid scores.
5. Numeric operation adds a new score.
6. Calculate the sum of all valid scores.

Core Idea:
Every new operation depends on the previously
recorded scores, so Stack is suitable.

Time Complexity:
O(n)

Auxiliary Space:
O(n)

Learning:
1. Stack Operations
2. push_back() and pop_back()
3. Accessing Previous Elements
4. Simulation
*/

int calPoints(const vector<string> &operations)
{
    vector<int> scores;

    for (const string &op : operations)
    {
        if (op == "C")
        {
            scores.pop_back();
        }
        else if (op == "D")
        {
            scores.push_back(2 * scores.back());
        }
        else if (op == "+")
        {
            int n = scores.size();

            scores.push_back(scores[n - 1] + scores[n - 2]);
        }
        else
        {
            scores.push_back(stoi(op));
        }
    }

    int total = 0;

    for (int score : scores)
    {
        total += score;
    }

    return total;
}

/*
Example:

Input:

operations = ["5", "-2", "4", "C", "D", "9", "+", "+"]

Output:
27


Dry Run:

Initially:
scores = []

Operation 1: "5"

Numeric score.

scores = [5]

Operation 2: "-2"

Numeric score.

scores = [5, -2]

Operation 3: "4"

Numeric score.

scores = [5, -2, 4]

Operation 4: "C"

Remove the last score.

scores = [5, -2]

Operation 5: "D"

Double the last score.

D = 2 x (-2) = -4

scores = [5, -2, -4]

Operation 6: "9"

Numeric score.

scores = [5, -2, -4, 9]

Operation 7: "+"

Add the last two scores.

9 + (-4) = 5

scores = [5, -2, -4, 9, 5]

Operation 8: "+"

Add the last two scores.

9 + 5 = 14

scores = [5, -2, -4, 9, 5, 14]

Final Calculation:

Total = 5 - 2 - 4 + 9 + 5 + 14

Total = 27


Pattern Recognition:

Use Stack when:
1. Operations depend on the most recent elements.
2. We need to remove the most recent element.
3. We need to access the last one or two elements.
4. New values are added and removed dynamically.

Fast Recall:

"C" -> pop_back()
"D" -> 2 x last score
"+" -> last score + second-last score
Number -> stoi(op)


Complexity Analysis:

Let n = number of operations.

Processing Operations:
O(n)

Calculating Final Sum:
O(n)

Total Time Complexity:
O(n)

Auxiliary Space:
O(n), for storing valid scores.


Edge Cases:

1. Only one numeric operation.
2. Multiple consecutive "C" operations.
3. Negative scores.
4. Multiple "D" operations.
5. Multiple "+" operations.
6. Removing a previously doubled score.


Common Mistakes:

1. Using pop_back() without a valid score.
2. Using "+" when fewer than two scores exist.
3. Forgetting that "C" removes the last valid score.
4. Forgetting to convert numeric strings using stoi().
5. Calculating the total before processing all operations.


Revision Notes:

1. Use vector as a Stack.
2. push_back() inserts a new score.
3. pop_back() removes the last score.
4. back() accesses the most recent score.
5. Use the last two elements for "+".
6. Sum all remaining valid scores.

Important:
The problem guarantees that every operation
is valid, so pop_back() and previous-score
accesses always have the required elements.
*/

int main()
{
    vector<string> operations =
        {
            "5", "-2", "4", "C", "D", "9", "+", "+"};

    cout << calPoints(operations) << '\n';

    return 0;
}
