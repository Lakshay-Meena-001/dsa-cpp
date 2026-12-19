
/*
Question:
Generate all unique combinations of candidates whose sum
equals the given target.

The same candidate can be selected unlimited times.

Input:
candidates = {2, 3, 6, 7}
target = 7

Output:
{2, 2, 3}
{7}

Approach:
1. Sort the candidates in increasing order.
2. Start recursion from index 0 with an empty current combination.
3. Track the remaining target instead of calculating the sum
   of current repeatedly.
4. If target == 0, store the current combination.
5. Iterate through candidates starting from startIndex.
6. If the current candidate is greater than the remaining target,
   stop the loop because the candidates are sorted.
7. Add the current candidate to current.
8. Recursively process the remaining target after subtracting
   the selected candidate.
9. Pass i as the next startIndex because the same candidate
   can be reused.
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
        // Pruning:
        // If the current candidate exceeds the remaining target,
        // all subsequent candidates will also exceed the target.
        if (candidates[i] > target)
        {
            break;
        }

        // Choose:
        // Add the current candidate to the combination.
        current.push_back(candidates[i]);

        // Explore:
        // Pass i because the same candidate can be reused.
        generateCombinations(candidates, target - candidates[i], i, current, result);

        // Undo:
        // Remove the selected candidate to restore the previous state.
        current.pop_back();
    }
}

int main()
{
    vector<int> candidates = {2, 3, 6, 7};

    int target = 7;

    // Sort candidates to maintain a consistent combination order
    // and enable pruning.
    sort(candidates.begin(), candidates.end());

    // Stores the combination currently being generated.
    vector<int> current;

    // Stores all valid combinations.
    vector<vector<int>> result;

    // Initial Recursive Call:
    // Start from index 0 with the complete target.
    generateCombinations(candidates, target, 0, current, result);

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
Multiple Choice Recursion
Unlimited Element Reuse
Start Index
Backtracking
Choose -> Explore -> Undo
Pruning
Remaining Target Technique
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
candidates = {2, 3, 6, 7}
target = 7

After Sorting:
candidates = {2, 3, 6, 7}

Initial State:
current = {}
target = 7
startIndex = 0

Initial Call:
generateCombinations(candidates, 7, 0, current, result)

Important Rules:

1. Loop starts from startIndex.
2. The next recursive call receives i.
3. The remaining target decreases after selecting a candidate.
4. When target becomes zero, store current.
5. Since candidates are sorted, break when candidate > target.

Downward Journey:

                         target = 7
                         current = {}
                         startIndex = 0
                               |
                          Choose 2
                               |
                         target = 5
                         current = {2}
                         startIndex = 0
                         /             \
                    Choose 2          Choose 3
                       |                  |
                  target = 3         target = 2
                  {2, 2}             {2, 3}
                     |                   |
                 Choose 2            Choose 3
                     |                   |
                target = 1          target < 3
                {2, 2, 2}           Prune
                     |
                Choose 2
                     |
                target < 2
                  Prune

        Another valid branch:

        current = {2}
        target = 5
             |
          Choose 3
             |
        current = {2, 3}
        target = 2
             |
          Choose 2
             |
        current = {2, 3, 2}
        target = 0
             |
        Base Case -> Store

        Note:
        The actual traversal order follows the loop and
        recursive calls. The final combination is stored as
        {2, 2, 3}, not {2, 3, 2}, because the recursive
        call after choosing 3 starts at index 1 and cannot
        go back to index 0.

Detailed Execution:

1. Initial Call:

   generateCombinations(candidates, 7, 0, current, result)

   current = {}
   target = 7
   startIndex = 0

2. First Choice: Select 2

   At i = 0:

   candidates[0] = 2

   Check:
   2 > 7 -> false

   Choose 2.

   current = {2}
   remaining target = 7 - 2 = 5

   Recursive Call:

   generateCombinations(candidates, 5, 0, current, result)

3. Second Choice: Select 2 Again

   At i = 0:

   candidates[0] = 2

   Check:
   2 > 5 -> false

   Choose 2 again.

   current = {2, 2}
   remaining target = 5 - 2 = 3

   Recursive Call:

   generateCombinations(candidates, 3, 0, current, result)

4. Third Choice: Select 2 Again

   At i = 0:

   candidates[0] = 2

   Check:
   2 > 3 -> false

   Choose 2.

   current = {2, 2, 2}
   remaining target = 3 - 2 = 1

   Recursive Call:

   generateCombinations(candidates, 1, 0, current, result)

5. Pruning:

   At i = 0:

   candidates[0] = 2

   Check:
   2 > 1 -> true

   Break the loop.

   No further candidates can be selected.

   Return to current = {2, 2}.

6. Backtracking:

   Remove the last 2 using pop_back().

   current = {2, 2}
   target at this parent call = 3

   Continue the loop at the parent level.

7. Next Choice: Select 3

   At i = 1:

   candidates[1] = 3

   Check:
   3 > 3 -> false

   Choose 3.

   current = {2, 2, 3}
   remaining target = 3 - 3 = 0

   Recursive Call:

   generateCombinations(candidates, 0, 1, current, result)

8. Base Case:

   target == 0 -> true

   Store {2, 2, 3} in result.

   Return.

9. Backtracking:

   Remove 3 using pop_back().

   current = {2, 2}

   The parent loop has no more candidates to explore.

   Return to current = {2}.

10. Explore Next Candidate from current = {2}

    At i = 1:

    candidates[1] = 3

    Choose 3.

    current = {2, 3}
    remaining target = 5 - 3 = 2

    Recursive Call:

    generateCombinations(candidates, 2, 1, current, result)

11. Try Candidate 3 Again:

    At i = 1:

    candidates[1] = 3

    Check:
    3 > 2 -> true

    Break the loop.

    Return to current = {2, 3}.

    No valid combination is generated from this branch.

12. Backtracking:

    Remove 3.

    current = {2}

    Continue the parent loop.

13. Try Candidate 6:

    At i = 2:

    candidates[2] = 6

    Check:
    6 > 5 -> true

    Break the loop.

    Candidate 7 is also greater than 5.
    There is no reason to explore it.

    Return to current = {}.

14. Second First-Level Choice: Select 3

    At i = 1:

    candidates[1] = 3

    Choose 3.

    current = {3}
    remaining target = 7 - 3 = 4

    Recursive Call:

    generateCombinations(candidates, 4, 1, current, result)

    Candidate 3 can be selected again, but:

    3 > 4 -> false

    After choosing 3:

    current = {3, 3}
    remaining target = 1

    No candidate can fit into remaining target 1.

    This branch is pruned.

    Other candidates 6 and 7 are also too large.

15. Third First-Level Choice: Select 6

    At i = 2:

    6 > 7 -> false

    Choose 6.

    current = {6}
    remaining target = 1

    No candidate can fit into remaining target 1.

    Prune the branch.

16. Fourth First-Level Choice: Select 7

    At i = 3:

    7 > 7 -> false

    Choose 7.

    current = {7}
    remaining target = 0

    Base Case reached.

    Store {7} in result.

17. Final Backtracking:

    All first-level choices have been explored.

    Remove 7 and restore current = {}.

    The initial recursive call returns.

Final Output:

{ 2 2 3 }
{ 7 }

Return Journey:

generateCombinations(target = 0, current = {2, 2, 3})
    Base Case -> Store {2, 2, 3} -> Return

generateCombinations(target = 1, current = {2, 2, 2})
    Candidate 2 exceeds target -> Prune -> Return

generateCombinations(target = 3, current = {2, 2})
    All choices completed -> Return

generateCombinations(target = 2, current = {2, 3})
    Candidate 3 exceeds target -> Prune -> Return

generateCombinations(target = 5, current = {2})
    All choices completed -> Return

generateCombinations(target = 1, current = {3, 3})
    Candidate 3 exceeds target -> Prune -> Return

generateCombinations(target = 4, current = {3})
    All choices completed -> Return

generateCombinations(target = 1, current = {6})
    Candidate 2 exceeds target -> Prune -> Return

generateCombinations(target = 0, current = {7})
    Base Case -> Store {7} -> Return

generateCombinations(target = 7, current = {})
    All choices completed -> Return

Time Complexity:
O(N^(T/M + 1))

Where:
N = Number of candidates.
T = Target value.
M = Smallest candidate value.

Explanation:
1. Candidates are positive integers.
2. The maximum number of elements in a valid combination
   is floor(T / M).
3. At each level, the algorithm can consider up to N candidates.
4. The search tree therefore has a polynomial-depth
   branching structure bounded by O(N^(T/M + 1)).
5. Copying each valid combination into result also takes
   time proportional to its length.

This is a commonly used upper-bound style estimate,
not a tight bound for every input.

Auxiliary Space Complexity:
O(T / M)

Explanation:
1. Every selected candidate is at least M.
2. Therefore, no valid recursion path can contain
   more than floor(T / M) elements.
3. current stores at most floor(T / M) elements.
4. The recursion stack has the same maximum depth.

Output Space Complexity:
O(K * T / M)

Where:
K = Number of valid combinations.

Explanation:
1. The result vector stores K valid combinations.
2. Each combination contains at most floor(T / M) elements.
3. Therefore, output storage is O(K * T / M).

Important Observations:

1. This problem uses Combination Recursion.

2. A combination is a selection of elements where
   the order does not matter.

3. The recursive state consists of:
   candidates, target, startIndex, current and result.

4. target represents the remaining sum required.

5. startIndex controls which candidates can be selected
   in the current recursive branch.

6. The base case is:
   target == 0

7. At the base case, the current combination is complete.

8. The candidates array is sorted before recursion.

9. Sorting helps maintain a consistent order and enables pruning.

10. The loop starts from startIndex rather than index 0.

11. This prevents selecting earlier candidates after
    moving to a later candidate.

12. The next recursive call receives i, not i + 1.

13. Passing i allows the same candidate to be reused.

14. Passing i + 1 would prevent reuse of the current candidate.

15. This is the key difference between Combination Sum
    and Combination Sum II.

16. push_back(candidates[i]) performs the Choose operation.

17. The recursive call performs the Explore operation.

18. pop_back() performs the Undo operation.

19. target is passed by value.
    Every recursive call gets its own remaining target.

20. current and result are passed by reference to avoid
    unnecessary copying during recursion.

21. candidates is passed as a const reference because
    the recursive function does not modify it.

22. The remaining target technique avoids recalculating
    the sum of current at every recursive call.

23. The pruning condition is:

    candidates[i] > target

24. Because candidates are sorted, once a candidate is
    greater than target, all subsequent candidates
    will also be too large.

25. break stops the loop because no later candidate
    can produce a valid combination.

26. continue would skip only the current candidate,
    whereas break skips the remaining candidates too.

27. The input candidates are distinct positive integers
    according to the LeetCode problem constraints.

28. Every combination is generated in non-decreasing order.

29. The same combination cannot be generated in multiple
    orders because recursion never moves to an earlier index.

30. For an input with no valid combination, result remains empty.

31. For example:

    candidates = {2, 3}
    target = 1

    Output = {}

32. For target = 0, the initial call immediately stores
    the empty combination. LeetCode's constraints specify
    target >= 1.

33. This problem demonstrates the difference between
    permutation recursion and combination recursion.

34. Permutations:
    The same elements can be selected in different orders.

35. Combinations:
    We maintain a starting index to avoid different
    orderings of the same selection.

36. This pattern is useful in:
    Combination Sum,
    Combination Sum II,
    Combination Sum III,
    Subset Generation,
    and other combination-based search problems.

37. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.

38. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    combinationSum() method, not this driver code.
*/
