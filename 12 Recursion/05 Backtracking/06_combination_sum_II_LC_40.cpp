
/*
Question:
Generate all unique combinations of candidates whose sum
equals the given target.

Each candidate can be used at most once in a combination.
The input array may contain duplicate elements.

Input:
candidates = {10, 1, 2, 7, 6, 1, 5}
target = 8

Output:
{1, 1, 6}
{1, 2, 5}
{1, 7}
{2, 6}

Approach:
1. Sort the candidates so that duplicate elements become adjacent.
2. Start recursion from index 0 with an empty current combination.
3. Track the remaining target instead of recalculating the sum.
4. If target == 0, store the current combination.
5. Iterate through candidates starting from startIndex.
6. Skip a duplicate candidate if it has already been considered
   at the same recursion level.
7. If the current candidate exceeds the remaining target,
   stop the loop because the array is sorted.
8. Add the selected candidate to current.
9. Recursively process the remaining target using i + 1,
   because each index can be used only once.
10. After returning, remove the selected candidate using pop_back().
11. Continue exploring the remaining candidates.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Generates all unique combinations whose sum equals target.
void generateCombinations(const vector<int> &candidates, int target, int startIndex, vector<int> &current, vector<vector<int>> &result)
{
    // Base Case:
    // The required target has been achieved.
    if (target == 0)
    {
        // Store the complete valid combination.
        result.push_back(current);
        return;
    }

    // Explore candidates starting from startIndex.
    for (int i = startIndex; i < candidates.size(); i++)
    {
        // Duplicate Handling:
        // Skip the current duplicate if the same value
        // has already been considered at this recursion level.
        if (i > startIndex && candidates[i] == candidates[i - 1])
        {
            continue;
        }

        // Pruning:
        // Since candidates are sorted, all subsequent candidates
        // will also exceed the remaining target.
        if (candidates[i] > target)
        {
            break;
        }

        // Choose:
        // Add the current candidate to the combination.
        current.push_back(candidates[i]);

        // Explore:
        // Pass i + 1 because each array index can be used only once.
        generateCombinations(candidates, target - candidates[i], i + 1, current, result);

        // Undo:
        // Remove the selected candidate to restore the previous state.
        current.pop_back();
    }
}

int main()
{
    vector<int> candidates = {10, 1, 2, 7, 6, 1, 5};

    int target = 8;

    // Sort candidates so duplicates become adjacent.
    sort(candidates.begin(), candidates.end());

    // Stores the combination currently being generated.
    vector<int> current;

    // Stores all unique valid combinations.
    vector<vector<int>> result;

    // Initial Recursive Call:
    // Start from index 0 with the complete target.
    generateCombinations(candidates, target, 0, current, result);

    // Print all generated combinations.
    cout << "All Unique Combinations:" << endl;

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
Duplicate Handling
Same-Level Duplicate Skipping
Start Index
Single Element Usage
Backtracking
Choose -> Explore -> Undo
Pruning
Remaining Target Technique
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
candidates = {10, 1, 2, 7, 6, 1, 5}
target = 8

After Sorting:
candidates = {1, 1, 2, 5, 6, 7, 10}

Index:
             0  1  2  3  4  5   6
candidates = {1, 1, 2, 5, 6, 7, 10}

Initial State:
current = {}
target = 8
startIndex = 0

Initial Call:
generateCombinations(candidates, 8, 0, current, result)

Important Rules:

1. Loop starts from startIndex.
2. Duplicate condition:
   i > startIndex && candidates[i] == candidates[i - 1]

3. The next recursive call receives i + 1.
4. The remaining target decreases after selecting a candidate.
5. When target becomes zero, store current.
6. Since candidates are sorted, break when candidate > target.

Downward Journey:

                         target = 8
                         current = {}
                         startIndex = 0
                               |
                          Choose 1
                               |
                         target = 7
                         current = {1}
                         startIndex = 1
                         /              \
                    Choose 1           Choose 2
                       |                  |
                  target = 6         target = 5
                  {1, 1}             {1, 2}
                  start = 2          start = 3
                      |                  |
                  Choose 2           Choose 5
                      |                  |
                target = 4         target = 0
                {1,1,2}            {1,2,5}
                      |                  |
                   Prune             Store

        Another branch:

        current = {1}
        target = 7
             |
          Choose 6
             |
        current = {1, 6}
        target = 1
             |
        No candidate fits
             |
          Prune

        Another branch:

        current = {1}
        target = 7
             |
          Choose 7
             |
        current = {1, 7}
        target = 0
             |
           Store

        Another first-level branch:

        current = {}
        target = 8
             |
          Choose 2
             |
        current = {2}
        target = 6
             |
          Choose 6
             |
        current = {2, 6}
        target = 0
             |
           Store

Detailed Execution:

1. Initial Call:

   generateCombinations(candidates, 8, 0, current, result)

   current = {}
   target = 8
   startIndex = 0

2. First Choice: Select the First 1

   At i = 0:

   candidates[0] = 1

   Duplicate condition:
   i > startIndex -> 0 > 0 -> false

   Pruning condition:
   1 > 8 -> false

   Choose 1.

   current = {1}
   remaining target = 8 - 1 = 7

   Recursive Call:

   generateCombinations(candidates, 7, 1, current, result)

3. Second Choice: Select the Second 1

   At i = 1:

   candidates[1] = 1

   Duplicate condition:

   i > startIndex -> 1 > 1 -> false

   Therefore, this duplicate is allowed.

   Choose 1.

   current = {1, 1}
   remaining target = 7 - 1 = 6

   Recursive Call:

   generateCombinations(candidates, 6, 2, current, result)

4. Third Choice: Select 2

   At i = 2:

   candidates[2] = 2

   Duplicate condition -> false

   Pruning condition:
   2 > 6 -> false

   Choose 2.

   current = {1, 1, 2}
   remaining target = 6 - 2 = 4

   Recursive Call:

   generateCombinations(candidates, 4, 3, current, result)

5. Pruning:

   At i = 3:

   candidates[3] = 5

   Check:
   5 > 4 -> true

   Break the loop.

   No further candidate can fit.

   Return to current = {1, 1}.

6. Backtracking:

   Remove 2 using pop_back().

   current = {1, 1}

   Continue the parent loop.

   At i = 3:

   candidates[3] = 5

   Check:
   5 > 6 -> false

   Choose 5.

   current = {1, 1, 5}
   remaining target = 6 - 5 = 1

   Next recursive call starts from index 4.

   Candidate 6 exceeds target 1.

   Prune the branch.

   Return and remove 5.

7. Select 6:

   At i = 4:

   candidates[4] = 6

   Choose 6.

   current = {1, 1, 6}
   remaining target = 0

   Recursive Call:

   generateCombinations(candidates, 0, 5, current, result)

   Base Case:

   target == 0 -> true

   Store {1, 1, 6} in result.

   Return and remove 6.

8. Complete Branch Beginning with {1, 1}:

   No more candidates can produce another valid combination.

   Return to current = {1}.

9. Same-Level Duplicate Skipping:

   At the recursion level where current = {},
   the loop eventually reaches i = 1.

   Check:

   i > startIndex -> 1 > 0 -> true

   candidates[1] == candidates[0] -> true

   Therefore, skip this second 1.

   Why?

   The first 1 has already been explored as a choice
   at this same recursion level.

10. Select 2 After the First 1:

    At i = 2:

    candidates[2] = 2

    Choose 2.

    current = {1, 2}
    remaining target = 7 - 2 = 5

    Recursive call starts from index 3.

11. Select 5:

    At i = 3:

    candidates[3] = 5

    Choose 5.

    current = {1, 2, 5}
    remaining target = 0

    Base Case reached.

    Store {1, 2, 5} in result.

    Return and undo 5.

12. Continue Exploring:

    At the same recursion level, try 6.

    6 > 5 -> true

    Break the loop.

    Return to current = {1}.

13. Select 6 After the First 1:

    At i = 4:

    candidates[4] = 6

    Choose 6.

    current = {1, 6}
    remaining target = 1

    The next available candidate is 7.

    7 > 1 -> true

    Prune the branch.

    Return and undo 6.

14. Select 7 After the First 1:

    At i = 5:

    candidates[5] = 7

    Choose 7.

    current = {1, 7}
    remaining target = 0

    Base Case reached.

    Store {1, 7} in result.

    Return and undo 7.

15. Complete First-Level Branch Beginning with 1:

    All valid combinations beginning with the first 1
    have been explored.

    Remove 1 and restore current = {}.

16. Select 2 at the Initial Level:

    At i = 2:

    candidates[2] = 2

    Choose 2.

    current = {2}
    remaining target = 6

    Recursive Call:

    generateCombinations(candidates, 6, 3, current, result)

17. Select 5:

    At i = 3:

    candidates[3] = 5

    Choose 5.

    current = {2, 5}
    remaining target = 1

    No later candidate can fit.

    Prune and backtrack.

18. Select 6:

    At i = 4:

    candidates[4] = 6

    Choose 6.

    current = {2, 6}
    remaining target = 0

    Base Case reached.

    Store {2, 6} in result.

    Return and undo 6.

19. Remaining First-Level Choices:

    Candidate 7:

    7 > 6 -> Break.

    Candidate 10:

    Already beyond the pruning boundary.

    Return to the initial call.

20. Final Backtracking:

    All choices are completed.

    Every selected element is removed.
    Every recursive call returns.

    Final current = {}

Final Output:

{ 1 1 6 }
{ 1 2 5 }
{ 1 7 }
{ 2 6 }

Return Journey:

generateCombinations(target = 0, current = {1, 1, 6})
    Base Case -> Store {1, 1, 6} -> Return

generateCombinations(target = 1, current = {1, 1, 5})
    No candidate fits -> Prune -> Return

generateCombinations(target = 4, current = {1, 1, 2})
    Candidate 5 exceeds target -> Prune -> Return

generateCombinations(target = 6, current = {1, 1})
    All choices completed -> Return

generateCombinations(target = 0, current = {1, 2, 5})
    Base Case -> Store {1, 2, 5} -> Return

generateCombinations(target = 5, current = {1, 2})
    Remaining choices completed -> Return

generateCombinations(target = 1, current = {1, 6})
    No candidate fits -> Prune -> Return

generateCombinations(target = 0, current = {1, 7})
    Base Case -> Store {1, 7} -> Return

generateCombinations(target = 7, current = {1})
    All choices completed -> Return

Initial recursion level:
    Skip the second 1 as a same-level duplicate.

generateCombinations(target = 1, current = {2, 5})
    No candidate fits -> Prune -> Return

generateCombinations(target = 0, current = {2, 6})
    Base Case -> Store {2, 6} -> Return

generateCombinations(target = 8, current = {})
    All unique combinations generated -> Return

Time Complexity:
O(2^N * N)

Where:
N = Number of candidates.

Explanation:
1. Each candidate index can either be selected or not selected.
2. Therefore, the search space is bounded by O(2^N).
3. Sorting requires O(N log N) time.
4. Copying each valid combination into result can take O(N).
5. Therefore, a safe worst-case upper bound is O(N * 2^N).

Auxiliary Space Complexity:
O(N)

Explanation:
1. Each recursive call moves to a larger index.
2. Maximum recursion depth is N + 1 calls.
3. current can store at most N elements.
4. The recursion stack and current require O(N) space.
5. Sorting may also use implementation-dependent stack space.

Output Space Complexity:
O(K * N)

Where:
K = Number of unique valid combinations.

Explanation:
1. The result vector stores K unique combinations.
2. Each combination contains at most N elements.
3. Therefore, output storage is bounded by O(K * N).

Important Observations:

1. This problem uses Combination Recursion with Duplicate Handling.

2. The recursive state consists of:
   candidates, target, startIndex, current and result.

3. Sorting places duplicate elements next to each other.

4. The base case is:
   target == 0

5. At the base case, one complete valid combination
   has been generated.

6. The loop starts from startIndex.

7. The next recursive call receives i + 1.

8. Passing i + 1 ensures that the same array index
   cannot be selected again.

9. Different indices can contain equal values.
   Those different occurrences can both be selected.

10. The duplicate skipping condition is:

    i > startIndex &&
    candidates[i] == candidates[i - 1]

11. i > startIndex identifies a repeated value choice
    at the same recursion level.

12. candidates[i] == candidates[i - 1] identifies
    equal adjacent values.

13. If both conditions are true, the current duplicate
    choice is skipped.

14. The condition is i > startIndex, not i > 0.

15. Using i > 0 would incorrectly skip a valid duplicate
    at a deeper recursion level.

16. For example, {1, 1} must remain a valid combination
    when both occurrences are available and target is 2.

17. Same-level duplicate choices are skipped, but
    different-level duplicate values are allowed.

18. push_back(candidates[i]) performs the Choose operation.

19. The recursive call performs the Explore operation.

20. pop_back() performs the Undo operation.

21. The remaining target technique avoids recalculating
    the sum of current.

22. The pruning condition is:

    candidates[i] > target

23. Because candidates are sorted, break is safe when
    the current candidate exceeds the remaining target.

24. continue skips only one candidate.
    break terminates the remaining loop.

25. Every combination is generated in non-decreasing order.

26. The same combination cannot be generated in different
    orders because earlier indices are never revisited.

27. This problem differs from Combination Sum:

    Combination Sum:
    Recursive call receives i.
    Same candidate can be reused.

    Combination Sum II:
    Recursive call receives i + 1.
    Same index cannot be reused.

28. This problem also differs from Permutations II.

    Permutations II:
    Uses a used array and same-level duplicate handling
    based on used[i - 1] == false.

    Combination Sum II:
    Uses startIndex and same-level duplicate handling
    based on i > startIndex.

29. Duplicate handling is based on the structure of
    the recursion, not simply on the fact that values
    are equal.

30. If no valid combination exists, result remains empty.

31. For an input containing duplicate values, multiple
    occurrences may be selected, but the same combination
    of values is stored only once.

32. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    combinationSum2() method, not this driver code.

33. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.
*/
