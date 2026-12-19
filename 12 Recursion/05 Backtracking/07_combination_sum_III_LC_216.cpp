
/*
Question:
Generate all unique combinations of exactly k numbers
from 1 to 9 whose sum equals n.

Each number can be used at most once.

Input:
k = 3
n = 7

Output:
{1, 2, 4}

Approach:
1. Start recursion from number 1 with an empty current combination.
2. Track how many numbers have been selected using current.size().
3. Track the remaining sum using remaining.
4. If exactly k numbers have been selected, store the combination
   only if remaining == 0.
5. If remaining becomes negative, stop exploring that branch.
6. Iterate through available numbers from start to 9.
7. Add the selected number to current.
8. Recursively process the next number using i + 1,
   because each number can be used only once.
9. After returning, remove the selected number using pop_back().
10. Prune branches when the remaining available numbers are
    insufficient to select k numbers.
11. Prune branches when the minimum or maximum possible sum
    cannot reach the remaining target.
*/

#include <iostream>
#include <vector>
using namespace std;

// Generates combinations of exactly k numbers whose sum equals n.
void generateCombinations(int start, int k, int remaining, vector<int> &current, vector<vector<int>> &result)
{
    // Base Case:
    // Exactly k numbers have been selected.
    if (current.size() == k)
    {
        // Store the combination only if the required sum is achieved.
        if (remaining == 0)
        {
            result.push_back(current);
        }

        return;
    }

    // Pruning:
    // A negative remaining target cannot be recovered
    // because all available numbers are positive.
    if (remaining < 0)
    {
        return;
    }

    // Calculate how many more numbers must be selected.
    int needed = k - current.size();

    // Pruning:
    // Not enough numbers are available to complete the combination.
    if (10 - start < needed)
    {
        return;
    }

    // Calculate the minimum possible sum using the next
    // 'needed' available consecutive numbers.
    int minimumSum = 0;

    for (int i = 0; i < needed; i++)
    {
        minimumSum += start + i;
    }

    // Calculate the maximum possible sum using the largest
    // 'needed' numbers from 1 to 9.
    int maximumSum = 0;

    for (int i = 0; i < needed; i++)
    {
        maximumSum += 9 - i;
    }

    // Pruning:
    // If remaining is outside the possible sum range,
    // this branch cannot produce a valid combination.
    if (remaining < minimumSum || remaining > maximumSum)
    {
        return;
    }

    // Explore available numbers from start to 9.
    // Leave enough numbers for the remaining selections.
    for (int i = start; i <= 10 - needed; i++)
    {
        // Choose:
        // Add the current number to the combination.
        current.push_back(i);

        // Explore:
        // Move to i + 1 because each number can be used only once.
        generateCombinations(i + 1, k, remaining - i, current, result);

        // Undo:
        // Remove the selected number to restore the previous state.
        current.pop_back();
    }
}

int main()
{
    int k = 3;
    int n = 7;

    // Stores the combination currently being generated.
    vector<int> current;

    // Stores all valid combinations.
    vector<vector<int>> result;

    // Initial Recursive Call:
    // Start from number 1 with the complete target.
    generateCombinations(1, k, n, current, result);

    // Print all generated combinations.
    cout << "All Valid Combinations:" << endl;

    for (const vector<int> &combination : result)
    {
        cout << "{ ";

        for (int element : combination)
        {
            cout << element << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}

/*
Pattern Used:
Combination Recursion
Fixed Range Selection
Multiple Constraints
Start Index
Single Element Usage
Backtracking
Choose -> Explore -> Undo
Pruning
Minimum and Maximum Sum Bounds
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
k = 3
n = 7

Available Numbers:
{1, 2, 3, 4, 5, 6, 7, 8, 9}

Initial State:
current = {}
start = 1
remaining = 7

Initial Call:
generateCombinations(1, 3, 7, current, result)

Important Rules:

1. Exactly k numbers must be selected.
2. Their sum must equal n.
3. Every selected number must be between 1 and 9.
4. The next recursive call receives i + 1.
5. Numbers are selected in increasing order.

Downward Journey:

                         current = {}
                         remaining = 7
                         start = 1
                              |
                         Choose 1
                              |
                         current = {1}
                         remaining = 6
                         start = 2
                         /            \
                    Choose 2        Choose 3
                       |               |
                  current={1,2}   current={1,3}
                  remaining=4     remaining=3
                  start=3         start=4
                      |               |
                  Choose 3        Choose 4
                      |               |
                 {1,2,3}          {1,3,4}
                 remaining=1      remaining=-1
                      |               |
                  No valid        Prune
                  completion
                      |
                  Backtrack
                      |
                  Choose 4
                      |
                 {1,2,4}
                 remaining=0
                      |
                   Store

Detailed Execution:

1. Initial Call:

   generateCombinations(1, 3, 7, current, result)

   current = {}
   start = 1
   remaining = 7

   needed = 3 - 0 = 3

   Minimum possible sum:
   1 + 2 + 3 = 6

   Maximum possible sum:
   9 + 8 + 7 = 24

   6 <= 7 <= 24

   The branch is possible.

2. First Choice: Select 1

   At i = 1:

   Choose 1.

   current = {1}
   remaining = 7 - 1 = 6

   Recursive Call:

   generateCombinations(2, 3, 6, current, result)

3. Second Choice: Select 2

   At i = 2:

   Choose 2.

   current = {1, 2}
   remaining = 6 - 2 = 4

   Recursive Call:

   generateCombinations(3, 3, 4, current, result)

4. Third Choice: Try 3

   At i = 3:

   Choose 3.

   current = {1, 2, 3}
   remaining = 4 - 3 = 1

   Recursive Call:

   generateCombinations(4, 3, 1, current, result)

   Base Case:

   current.size() == k

   3 == 3 -> true

   But remaining == 0 is false.

   Therefore, {1, 2, 3} is not stored.

   Return.

5. Backtracking:

   Remove 3 using pop_back().

   current = {1, 2}

   Continue the loop at the previous level.

6. Fourth Number: Select 4

   At i = 4:

   Choose 4.

   current = {1, 2, 4}
   remaining = 4 - 4 = 0

   Recursive Call:

   generateCombinations(5, 3, 0, current, result)

7. Base Case:

   current.size() == k

   3 == 3 -> true

   remaining == 0 -> true

   Store {1, 2, 4} in result.

   Return.

8. Backtracking:

   Remove 4.

   current = {1, 2}

   No further choices can complete this branch.

   Return to current = {1}.

9. Explore Next Choice: Select 3 After 1

   At i = 3:

   Choose 3.

   current = {1, 3}
   remaining = 6 - 3 = 3

   Recursive Call:

   generateCombinations(4, 3, 3, current, result)

   needed = 3 - 2 = 1

   Minimum possible sum = 4

   Maximum possible sum = 9

   Since remaining = 3 is less than minimumSum = 4,
   prune this branch immediately.

10. Explore Next Choice: Select 4 After 1

    At i = 4:

    current = {1, 4}
    remaining = 6 - 4 = 2

    needed = 1

    Minimum possible sum = 5

    remaining = 2 is too small.

    Prune this branch.

11. Remaining Choices After Selecting 1:

    All further numbers are even larger.

    The branch cannot produce a valid combination.

    Backtrack and remove 1.

12. Explore Other First-Level Choices:

    Select 2:

    current = {2}
    remaining = 5

    The minimum possible sum of two remaining numbers
    starting from 3 is 3 + 4 = 7.

    Since 5 < 7, prune.

    Select 3:

    current = {3}
    remaining = 4

    The minimum possible sum of two remaining numbers
    starting from 4 is 4 + 5 = 9.

    Since 4 < 9, prune.

    The remaining first-level choices are also impossible.

13. Final Backtracking:

    Every recursive branch returns.

    All selected elements are removed.

    Final current = {}

Final Output:

{ 1 2 4 }

Return Journey:

generateCombinations(current = {1, 2, 3}, remaining = 1)
    Exactly 3 numbers selected -> Invalid sum -> Return

generateCombinations(current = {1, 2, 4}, remaining = 0)
    Base Case -> Store {1, 2, 4} -> Return

generateCombinations(current = {1, 2}, remaining = 4)
    All choices completed -> Return

generateCombinations(current = {1, 3}, remaining = 3)
    Minimum possible sum exceeds remaining -> Prune -> Return

generateCombinations(current = {1, 4}, remaining = 2)
    Minimum possible sum exceeds remaining -> Prune -> Return

generateCombinations(current = {1}, remaining = 6)
    All choices completed -> Return

generateCombinations(current = {2}, remaining = 5)
    Minimum possible sum exceeds remaining -> Prune -> Return

generateCombinations(current = {3}, remaining = 4)
    Minimum possible sum exceeds remaining -> Prune -> Return

generateCombinations(current = {})
    All valid combinations generated -> Return

Time Complexity:
O(C(9, k) * k)

Explanation:
1. We select exactly k numbers from the fixed set {1, ..., 9}.
2. There are at most C(9, k) possible selections.
3. Every complete combination contains k elements.
4. Copying each valid combination into result takes O(k).
5. Therefore, the output-sensitive upper bound is
   O(C(9, k) * k), in addition to the search work.

Since the candidate range is fixed to 1 through 9,
the entire search space is bounded by 2^9 possibilities.

Auxiliary Space Complexity:
O(k)

Explanation:
1. At most k numbers are selected in current.
2. Maximum recursion depth is k + 1 calls.
3. No used array is required.
4. Therefore, auxiliary space is O(k).

Output Space Complexity:
O(K * k)

Where:
K = Number of valid combinations.

Explanation:
1. The result vector stores K valid combinations.
2. Every combination contains exactly k numbers.
3. Therefore, output storage is O(K * k).

Important Observations:

1. This problem uses Combination Recursion with Multiple Constraints.

2. The recursive state consists of:
   start, k, remaining, current and result.

3. The available number range is fixed:
   1 to 9.

4. The base case is reached when:
   current.size() == k

5. Reaching k selected numbers is not enough.
   The remaining target must also be zero.

6. If exactly k numbers have been selected but
   remaining != 0, the branch is invalid.

7. The next recursive call receives i + 1.

8. Passing i + 1 prevents reusing the same number.

9. start ensures that combinations are generated
   in increasing order.

10. Increasing order prevents generating different
    arrangements of the same combination.

11. The remaining target technique avoids recalculating
    the sum of current.

12. The negative remaining check is valid because
    all available numbers are positive.

13. The minimum possible sum uses the smallest available
    numbers needed to complete the combination.

14. The maximum possible sum uses the largest available
    numbers from the allowed range.

15. If remaining is smaller than minimumSum,
    no valid combination is possible.

16. If remaining is greater than maximumSum,
    no valid combination is possible.

17. The available-number check:

    10 - start < needed

    means there are not enough numbers left to
    complete the combination.

18. The loop upper bound:

    i <= 10 - needed

    prevents selecting a number when too few
    numbers would remain for future selections.

19. push_back(i) performs the Choose operation.

20. The recursive call performs the Explore operation.

21. pop_back() performs the Undo operation.

22. This problem does not need a used array because
    start and i + 1 already prevent index reuse.

23. This problem does not need sorting because the
    candidate range is already ordered from 1 to 9.

24. Unlike Combination Sum, candidates cannot be reused.

25. Unlike Combination Sum II, there are no duplicate
    input values because the candidate range contains
    each number from 1 to 9 exactly once.

26. Unlike the previous two combination problems,
    we must track both the remaining sum and the
    number of elements still required.

27. For k = 1, only one number can be selected.
    That number must equal n and be between 1 and 9.

28. For k = 9, all numbers from 1 to 9 must be selected.
    Their sum is 45.

29. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    combinationSum3() method, not this driver code.

30. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.
*/
