
#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
Problem:
37_Summary_Ranges_LC_228.cpp

Pattern:
Array Traversal + Range Grouping

Approach:
1. Initialize start with the first element.
2. Traverse the array from the second element.
3. Check whether the current element is consecutive.
4. If not consecutive, store the previous range.
5. Start a new range from the current element.
6. Store the final range after traversal.

Core Idea:
Group consecutive numbers into a single range.

Time Complexity:
O(n)

Auxiliary Space:
O(1), excluding the output vector.

Learning:
1. Consecutive Element Detection
2. Range Formation
3. String Conversion
4. Single Pass Traversal
*/

vector<string> summaryRanges(const vector<int> &nums)
{
    vector<string> result;

    if (nums.empty())
    {
        return result;
    }

    int start = nums[0];

    for (int i = 1; i < nums.size(); i++)
    {
        if (nums[i] != nums[i - 1] + 1)
        {
            if (start == nums[i - 1])
            {
                result.push_back(to_string(start));
            }
            else
            {
                result.push_back(
                    to_string(start) + "->" + to_string(nums[i - 1]));
            }

            start = nums[i];
        }
    }

    if (start == nums.back())
    {
        result.push_back(to_string(start));
    }
    else
    {
        result.push_back(
            to_string(start) + "->" + to_string(nums.back()));
    }

    return result;
}

/*
Example:

Input:
nums = [0, 1, 2, 4, 5, 7]

Output:
["0->2", "4->5", "7"]

Explanation:

0, 1, 2 are consecutive.
4, 5 are consecutive.
7 has no consecutive neighbour.


Dry Run:

Initial:

start = 0
result = []

Iteration 1:

i = 1
nums[i] = 1
nums[i - 1] = 0

1 == 0 + 1

Consecutive.
Continue.

Iteration 2:

i = 2
nums[i] = 2
nums[i - 1] = 1

2 == 1 + 1

Consecutive.
Continue.

Iteration 3:

i = 3
nums[i] = 4
nums[i - 1] = 2

4 != 2 + 1

Range completed:

start = 0
end = 2

Store:
"0->2"

Update:
start = 4

Iteration 4:

i = 4
nums[i] = 5
nums[i - 1] = 4

5 == 4 + 1

Consecutive.
Continue.

Iteration 5:

i = 5
nums[i] = 7
nums[i - 1] = 5

7 != 5 + 1

Range completed:

Store:
"4->5"

Update:
start = 7

After Loop:

start = nums.back()

Only one element remains.

Store:
"7"

Final Answer:

["0->2", "4->5", "7"]


Pattern Recognition:

Use this pattern when:
1. Array elements are sorted.
2. Consecutive elements need to be grouped.
3. Continuous ranges must be represented compactly.

Fast Recall:

If:
nums[i] == nums[i - 1] + 1

Continue current range.

Otherwise:
Store previous range.
Start a new range from nums[i].

After loop:
Always store the final range.


Complexity Analysis:

Array Traversal:
O(n)

String Construction:
O(n) total output characters, assuming
integer-to-string conversion cost is bounded.

Time Complexity:
O(n)

Auxiliary Space:
O(1), excluding output.

Output Space:
O(n), for the resulting ranges.


Edge Cases:

1. Empty array.
2. Single element.
3. All elements consecutive.
4. No consecutive elements.
5. Multiple separate ranges.
6. Negative numbers.
7. Large integer values.


Common Mistakes:

1. Forgetting to store the final range.
2. Updating start before storing the previous range.
3. Comparing with the wrong previous element.
4. Using a range format for a single element.
5. Forgetting that sorted input is required.


Revision Notes:

1. Start a range from the first element.
2. Compare every element with its previous element.
3. Continue when consecutive.
4. Break and store the range when not consecutive.
5. Start the next range.
6. Store the final range after the loop.

Important:
The last range is handled separately because
the loop only stores a range when a break occurs.
*/

int main()
{
    vector<int> nums = {0, 1, 2, 4, 5, 7};

    vector<string> result = summaryRanges(nums);

    for (const string &range : result)
    {
        cout << range << " ";
    }

    cout << '\n';

    return 0;
}
