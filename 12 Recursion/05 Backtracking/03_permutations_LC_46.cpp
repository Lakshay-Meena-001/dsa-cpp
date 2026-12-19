
/*
Question:
Generate all possible permutations of an array using recursion.

Input:
nums = {1, 2, 3}

Output:
{1, 2, 3}
{1, 3, 2}
{2, 1, 3}
{2, 3, 1}
{3, 1, 2}
{3, 2, 1}

Approach:
1. Start with an empty current permutation.
2. Create a used array to track selected elements.
3. At every recursive call, iterate through all array elements.
4. If an element is already used, skip it.
5. Otherwise, add the element to current.
6. Mark the selected element as used.
7. Recursively generate the remaining positions.
8. After returning, remove the selected element using pop_back().
9. Mark the element as unused to restore the previous state.
10. When current.size() == nums.size(), store the complete permutation.
*/

#include <iostream>
#include <vector>
using namespace std;

// Generates all permutations using backtracking.
void generatePermutations(const vector<int> &nums, vector<int> &current, vector<bool> &used, vector<vector<int>> &result)
{
    // Base Case:
    // All array elements have been selected.
    if (current.size() == nums.size())
    {
        // Store the complete permutation.
        result.push_back(current);
        return;
    }

    // Explore every array element as a possible choice.
    for (int i = 0; i < nums.size(); i++)
    {
        // Skip the element if it has already been selected.
        if (used[i] == true)
        {
            continue;
        }

        // Choose:
        // Add the unused element to the current permutation.
        current.push_back(nums[i]);

        // Mark the selected element as used.
        used[i] = true;

        // Explore:
        // Recursively generate the remaining positions.
        generatePermutations(nums, current, used, result);

        // Undo:
        // Remove the selected element to restore the previous state.
        current.pop_back();

        // Mark the element as unused so it can be selected
        // in another permutation.
        used[i] = false;
    }
}

int main()
{
    vector<int> nums = {1, 2, 3};

    // Stores the permutation currently being generated.
    vector<int> current;

    // Tracks whether an element has already been selected.
    vector<bool> used(nums.size(), false);

    // Stores all generated permutations.
    vector<vector<int>> result;

    // Initial Recursive Call:
    // Start with an empty permutation.
    generatePermutations(nums, current, used, result);

    // Print all generated permutations.
    cout << "All Permutations:" << endl;

    for (const vector<int> &permutation : result)
    {
        cout << "{ ";

        for (int element : permutation)
        {
            cout << element << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}

/*
Pattern Used:
Permutation Recursion
Multiple Choice Recursion
Backtracking
Choose -> Explore -> Undo
Used Array
State Space Tree
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
nums = {1, 2, 3}

Initial State:
current = {}
used = {false, false, false}
result = {}

Initial Call:
generatePermutations(nums, current, used, result)

Downward Journey:

                              {}
                       /      |      \
                      1       2       3
                      |       |       |
                     {1}     {2}     {3}
                    /   \    /   \    /   \
                   2     3  1     3  1     2
                   |     |  |     |  |     |
                {1,2} {1,3}{2,1}{2,3}{3,1}{3,2}
                   |     |  |     |  |     |
                   3     2  3     1  2     1
                   |     |  |     |  |     |
                {1,2,3}{1,3,2}{2,1,3}{2,3,1}{3,1,2}{3,2,1}
                   |     |     |     |     |     |
                Store  Store Store Store Store Store

Detailed Execution:

1. Initial Call:

   generatePermutations(nums, current, used, result)

   current = {}
   used = {false, false, false}

2. First Choice: Select 1

   At i = 0:

   used[0] == false

   Choose 1.

   current = {1}
   used = {true, false, false}

   Recursive Call:

   generatePermutations(nums, {1}, used, result)

3. Second Choice: Select 2

   At i = 0:

   used[0] == true

   Skip 1.

   At i = 1:

   used[1] == false

   Choose 2.

   current = {1, 2}
   used = {true, true, false}

   Recursive Call:

   generatePermutations(nums, {1, 2}, used, result)

4. Third Choice: Select 3

   At i = 0:

   used[0] == true

   Skip 1.

   At i = 1:

   used[1] == true

   Skip 2.

   At i = 2:

   used[2] == false

   Choose 3.

   current = {1, 2, 3}
   used = {true, true, true}

   Recursive Call:

   generatePermutations(nums, {1, 2, 3}, used, result)

5. Base Case:

   current.size() == nums.size()

   3 == 3 -> true

   Store {1, 2, 3} in result.

   Return.

6. First Backtracking:

   Remove 3 using pop_back().

   Mark used[2] = false.

   current = {1, 2}
   used = {true, true, false}

   No other unused element is available.

   Return to current = {1}.

7. Second Choice at current = {1}:

   The loop continues at i = 2.

   used[2] == false

   Choose 3.

   current = {1, 3}
   used = {true, false, true}

   Recursive Call:

   generatePermutations(nums, {1, 3}, used, result)

8. Select Remaining Element 2:

   used[0] == true -> Skip 1.

   used[1] == false -> Select 2.

   current = {1, 3, 2}
   used = {true, true, true}

   Base Case reached.

   Store {1, 3, 2} in result.

   Return and undo 2.

9. Complete First Branch:

   Both choices after selecting 1 have been explored:

   {1, 2, 3}
   {1, 3, 2}

   Remove 1 using pop_back().

   Mark used[0] = false.

   current = {}
   used = {false, false, false}

10. Second First-Level Choice: Select 2

    At i = 1, choose 2.

    current = {2}
    used = {false, true, false}

    Remaining elements are 1 and 3.

    Select 1:

    current = {2, 1}

    Then select 3:

    current = {2, 1, 3}

    Store {2, 1, 3}.

    Backtrack and explore 3 before 1:

    current = {2, 3, 1}

    Store {2, 3, 1}.

    Restore current = {} and used = {false, false, false}.

11. Third First-Level Choice: Select 3

    At i = 2, choose 3.

    current = {3}
    used = {false, false, true}

    Remaining elements are 1 and 2.

    Select 1, then 2:

    current = {3, 1, 2}

    Store {3, 1, 2}.

    Backtrack and select 2, then 1:

    current = {3, 2, 1}

    Store {3, 2, 1}.

12. All Choices Completed:

    Every possible first element and every possible
    ordering of the remaining elements has been explored.

    All recursive calls return.

Final Output:

{ 1 2 3 }
{ 1 3 2 }
{ 2 1 3 }
{ 2 3 1 }
{ 3 1 2 }
{ 3 2 1 }

Return Journey:

Every recursive call returns after generating all
permutations possible from its current state.

generatePermutations(current = {1, 2, 3})
    Base Case -> Store {1, 2, 3} -> Return

generatePermutations(current = {1, 2})
    Remaining choices completed -> Return

generatePermutations(current = {1, 3, 2})
    Base Case -> Store {1, 3, 2} -> Return

generatePermutations(current = {1, 3})
    Remaining choices completed -> Return

generatePermutations(current = {1})
    Both branches completed -> Return

generatePermutations(current = {2, 1, 3})
    Base Case -> Store {2, 1, 3} -> Return

generatePermutations(current = {2, 3, 1})
    Base Case -> Store {2, 3, 1} -> Return

generatePermutations(current = {2})
    Both branches completed -> Return

generatePermutations(current = {3, 1, 2})
    Base Case -> Store {3, 1, 2} -> Return

generatePermutations(current = {3, 2, 1})
    Base Case -> Store {3, 2, 1} -> Return

generatePermutations(current = {3})
    Both branches completed -> Return

generatePermutations(current = {})
    All permutations generated -> Return

Time Complexity:
O(N * N!)

Explanation:
1. At the first position, there are N choices.
2. At the second position, there are N - 1 choices.
3. At the third position, there are N - 2 choices.
4. This continues until the final position has one choice.

   Total permutations:

   N * (N - 1) * (N - 2) * ... * 1

   = N!

5. Every complete permutation contains N elements.
6. Copying current into result takes O(N) time.
7. Therefore, total time complexity is O(N * N!).

Auxiliary Space Complexity:
O(N)

Explanation:
1. Maximum recursion depth is N + 1 calls.
2. current stores at most N elements.
3. used stores N boolean values.
4. The recursion stack, current and used array
   together require O(N) auxiliary space.

Output Space Complexity:
O(N * N!)

Explanation:
1. There are N! possible permutations.
2. Every permutation contains N elements.
3. The result vector stores all N! permutations.

Therefore, output storage requires O(N * N!) space.

Important Observations:

1. This problem uses Permutation Recursion.

2. A permutation is an arrangement of elements
   where the order matters.

3. The recursive state consists of:
   nums, current, used and result.

4. current stores the elements selected so far.

5. used tracks which array positions have already
   been selected.

6. The base case is:
   current.size() == nums.size()

7. At the base case, every input element has been
   selected exactly once.

8. The for loop explores every array position as a
   possible choice for the current position.

9. The condition used[i] == true prevents selecting
   the same array position again.

10. used[i] = true marks the selected position as unavailable.

11. used[i] = false restores the selected position
    during backtracking.

12. push_back(nums[i]) performs the Choose operation.

13. The recursive call performs the Explore operation.

14. pop_back() and used[i] = false perform the Undo operation.

15. Both the current permutation and the used array
    must be restored after every recursive branch.

16. nums, current, used and result are passed by reference.
    nums is const because it is not modified.

17. The used array is based on indices, not element values.

18. For distinct elements, the number of permutations is N!.

19. For an empty input array, the initial call reaches
    the base case and stores one empty permutation.

20. The order of the generated permutations depends on
    the order in which the loop explores elements.

21. This implementation assumes all input elements are distinct.
    Duplicate values require additional duplicate handling.

22. If the input is {1, 2, 3}, all six arrangements are unique.

23. If an element is selected, it cannot be selected again
    until its recursive branch has returned and it is restored.

24. Unlike Generate Parentheses, there is no separate
    validity constraint on the partial permutation.
    The used array ensures that no position is repeated.

25. Unlike Letter Combinations, choices are not obtained
    from a digit-to-letter mapping.
    Choices come directly from the unused array elements.

26. This problem demonstrates the concept of building
    an answer position by position.

27. The same approach can be extended to:
    Permutations II,
    Arrangement Problems,
    Ordering Problems,
    and other permutation-based searches.

28. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.

29. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    permute() method, not this driver code.
*/
