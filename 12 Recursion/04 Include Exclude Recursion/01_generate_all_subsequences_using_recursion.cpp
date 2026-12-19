/*
Question:
Generate all subsequences of an array using recursion.

Input:
arr = {1, 2, 3}

Output:
{1, 2, 3}
{1, 2}
{1, 3}
{1}
{2, 3}
{2}
{3}
{}

Approach:
1. Start from index 0 with an empty current subsequence.
2. At every index, make two choices:
   a. Include the current element.
   b. Exclude the current element.
3. If including, add the element to current.
4. Recursively process the next index.
5. After returning, remove the included element using pop_back().
6. Recursively explore the exclude choice.
7. When index == array size, store the current subsequence.
*/

#include <iostream>
#include <vector>
using namespace std;

// Generates all subsequences using Include/Exclude recursion.
void generateSubsequences(const vector<int> &arr, int index, vector<int> &current, vector<vector<int>> &result)
{
    // Base Case:
    // All array elements have been considered.
    if (index == arr.size())
    {
        // Store the generated subsequence.
        result.push_back(current);
        return;
    }

    // Include Choice:
    // Include the current element in the subsequence.
    current.push_back(arr[index]);

    // Recursive Call:
    // Process the next element after including the current element.
    generateSubsequences(arr, index + 1, current, result);

    // Backtracking:
    // Remove the current element to restore the previous state.
    current.pop_back();

    // Exclude Choice:
    // Skip the current element and process the next element.
    generateSubsequences(arr, index + 1, current, result);
}

int main()
{
    vector<int> arr = {1, 2, 3};

    // Stores the subsequence currently being generated.
    vector<int> current;

    // Stores all generated subsequences.
    vector<vector<int>> result;

    // Initial Recursive Call:
    // Start from index 0 with an empty subsequence.
    generateSubsequences(arr, 0, current, result);

    // Print all generated subsequences.
    cout << "All Subsequences:" << endl;

    for (const vector<int> &subsequence : result)
    {
        cout << "{ ";

        for (int element : subsequence)
        {
            cout << element << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}

/*
Pattern Used:
Include / Exclude Recursion
Two Recursive Choices
Decision Tree
Index as State
Backtracking
Void Recursion
Result Collection at Base Case

Dry Run:

Array:
{1, 2, 3}

Initial State:
current = {}
index = 0

Initial Call:
generateSubsequences(arr, 0, current, result)

Downward Journey:

                         index = 0, current = {}
                         /                    \
                    Include 1              Exclude 1
                       /                        \
              index = 1, {1}              index = 1, {}
                /       \                   /       \
          Include 2  Exclude 2        Include 2  Exclude 2
             /           \                /           \
       index = 2      index = 2       index = 2      index = 2
        {1, 2}          {1}              {2}            {}
         /  \           /  \             /  \          /  \
      +3    -3        +3    -3         +3   -3       +3   -3
       |     |         |     |          |    |        |    |
    {1,2,3}{1,2}    {1,3}  {1}        {2,3} {2}      {3}  {}

Detailed Execution:

1. Initial Call:
   generateSubsequences(0, {})

2. Include 1:
   current = {1}
   Call generateSubsequences(1, {1})

3. Include 2:
   current = {1, 2}
   Call generateSubsequences(2, {1, 2})

4. Include 3:
   current = {1, 2, 3}
   Call generateSubsequences(3, {1, 2, 3})

5. Base Case:
   Store {1, 2, 3}
   Return.

6. Exclude 3:
   current = {1, 2}
   Call generateSubsequences(3, {1, 2})

7. Base Case:
   Store {1, 2}
   Return.

8. Backtrack:
   Remove 2 using pop_back().
   current = {1}

9. Include 3:
   current = {1, 3}
   Store {1, 3} at the base case.

10. Exclude 3:
    current = {1}
    Store {1} at the base case.

11. Backtrack:
    Remove 1 using pop_back().
    current = {}

12. Explore Exclude 1:
    Repeat the same Include/Exclude process for 2 and 3.

Final Output:

{ 1 2 3 }
{ 1 2 }
{ 1 3 }
{ 1 }
{ 2 3 }
{ 2 }
{ 3 }
{ }

Return Journey:

Every recursive call returns after completing its subtree.

generateSubsequences(3, ...)
    Base Case -> Return

generateSubsequences(2, ...)
    Both choices completed -> Return

generateSubsequences(1, ...)
    Both choices completed -> Return

generateSubsequences(0, ...)
    Both choices completed -> Return

Time Complexity:
O(N * 2^N)

Explanation:
1. Every element has two choices:
   Include or Exclude.
2. Total possible subsequences = 2^N.
3. Each subsequence can contain at most N elements.
4. Copying current into result at each leaf can take O(N).

Therefore, total time complexity is O(N * 2^N).

Auxiliary Space Complexity:
O(N)

Explanation:
1. Maximum recursion depth = N + 1 calls.
2. Current subsequence stores at most N elements.
3. Both require O(N) auxiliary space.

Output Space Complexity:
O(N * 2^N)

Explanation:
There are 2^N subsequences, and each can contain up to N elements.

Important Observations:

1. Every array element has exactly two choices:
   Include or Exclude.

2. The recursive state consists of:
   index, current, arr and result.

3. index represents the element currently being considered.

4. index + 1 ensures that every element is considered exactly once.

5. The base case is reached when:
   index == arr.size().

6. At the base case, one complete subsequence has been generated.

7. The empty subsequence is also valid and must be included.

8. For N distinct elements, total subsequences = 2^N.

9. Include-first traversal determines the output order.
   Changing the order of recursive calls changes the output order,
   but not the set of generated subsequences.

10. push_back() performs the Include operation.

11. pop_back() restores the previous state.
    This is the Backtracking operation.

12. current and result are passed by reference to avoid
    unnecessary copying during recursive calls.

13. arr is passed as const reference because the original
    array is not modified.

14. For an empty array, the initial call immediately reaches
    the base case and stores the empty subsequence:
    {}

15. If the input contains duplicate values, this approach
    considers different positions independently.
    Duplicate-valued subsequences may appear.

16. For LeetCode 78 (Subsets), input elements are distinct.
    For LeetCode 90 (Subsets II), duplicate handling is required.

17. Recursion depth is O(N), but total work is exponential.

18. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.
*/