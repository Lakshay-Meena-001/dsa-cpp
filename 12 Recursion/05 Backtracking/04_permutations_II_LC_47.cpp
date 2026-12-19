
/*
Question:
Generate all unique permutations of an array that may
contain duplicate elements using recursion.

Input:
nums = {1, 1, 2}

Output:
{1, 1, 2}
{1, 2, 1}
{2, 1, 1}

Approach:
1. Sort the input array so that duplicate elements become adjacent.
2. Create an empty current permutation.
3. Create a used array to track selected elements.
4. Start recursion with an empty current permutation.
5. If current.size() == nums.size(), store the complete permutation.
6. Iterate through all array elements.
7. Skip an element if it has already been used.
8. Skip a duplicate element if its previous equal element
   has not been used in the current recursion path.
9. Add the selected element to current.
10. Mark its index as used.
11. Recursively generate the remaining positions.
12. After returning, remove the selected element using pop_back().
13. Mark the element as unused to restore the previous state.
14. Continue until all unique permutations have been generated.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Generates all unique permutations using backtracking.
void generatePermutations(const vector<int> &nums, vector<int> &current, vector<bool> &used, vector<vector<int>> &result)
{
    // Base Case:
    // All array elements have been selected.
    if (current.size() == nums.size())
    {
        // Store the complete unique permutation.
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

        // Duplicate Handling:
        // Skip the current duplicate if its previous equal element
        // has not been selected in the current recursion path.
        if (i > 0 && nums[i] == nums[i - 1] && used[i - 1] == false)
        {
            continue;
        }

        // Choose:
        // Add the selected element to the current permutation.
        current.push_back(nums[i]);

        // Mark the selected index as used.
        used[i] = true;

        // Explore:
        // Recursively generate the remaining positions.
        generatePermutations(nums, current, used, result);

        // Undo:
        // Remove the selected element to restore the previous state.
        current.pop_back();

        // Mark the element as unused.
        used[i] = false;
    }
}

int main()
{
    vector<int> nums = {1, 1, 2};

    // Sort the array so duplicate elements become adjacent.
    sort(nums.begin(), nums.end());

    // Stores the permutation currently being generated.
    vector<int> current;

    // Tracks whether an array index has already been selected.
    vector<bool> used(nums.size(), false);

    // Stores all unique permutations.
    vector<vector<int>> result;

    // Initial Recursive Call:
    // Start with an empty permutation.
    generatePermutations(nums, current, used, result);

    // Print all unique permutations.
    cout << "All Unique Permutations:" << endl;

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
Duplicate Handling
Sorting
Same-Level Duplicate Skipping
Used Array
Backtracking
Choose -> Explore -> Undo
State Space Tree
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
nums = {1, 1, 2}

After Sorting:
nums = {1, 1, 2}

Initial State:
current = {}
used = {false, false, false}
result = {}

Initial Call:
generatePermutations(nums, current, used, result)

Duplicate Skipping Condition:

if (i > 0 && nums[i] == nums[i - 1] && used[i - 1] == false)

Meaning:
1. Current index must have a previous index.
2. Current element must equal the previous element.
3. Previous equal element must not have been selected
   in the current recursion path.

If all conditions are true, skip the current element.

Downward Journey:

                              {}
                         /         \
                        1           2
                        |           |
                       {1}         {2}
                      /   \          |
                     1     2         1
                     |     |         |
                   {1,1} {1,2}     {2,1}
                     |     |         |
                     2     1         1
                     |     |         |
                 {1,1,2}{1,2,1}  {2,1,1}
                     |     |         |
                   Store Store     Store

Detailed Execution:

1. Initial Call:

   generatePermutations(nums, current, used, result)

   current = {}
   used = {false, false, false}

2. First Choice: Select the First 1

   At i = 0:

   used[0] == false

   Duplicate condition:
   i > 0 -> false

   Therefore, the element is allowed.

   Choose 1.

   current = {1}
   used = {true, false, false}

   Recursive Call:

   generatePermutations(nums, {1}, used, result)

3. Second Choice: Select the Second 1

   At i = 0:

   used[0] == true

   Skip because the first 1 is already selected.

   At i = 1:

   used[1] == false

   Check duplicate condition:

   i > 0                  -> true
   nums[1] == nums[0]     -> true
   used[0] == false       -> false

   The complete duplicate condition is false.

   Therefore, the second 1 is allowed.

   Choose 1.

   current = {1, 1}
   used = {true, true, false}

   Recursive Call:

   generatePermutations(nums, {1, 1}, used, result)

4. Third Choice: Select 2

   At i = 0:

   used[0] == true -> Skip.

   At i = 1:

   used[1] == true -> Skip.

   At i = 2:

   used[2] == false -> Select 2.

   current = {1, 1, 2}
   used = {true, true, true}

   Recursive Call:

   generatePermutations(nums, {1, 1, 2}, used, result)

5. Base Case:

   current.size() == nums.size()

   3 == 3 -> true

   Store {1, 1, 2} in result.

   Return.

6. Backtracking:

   Remove 2 using pop_back().

   Mark used[2] = false.

   current = {1, 1}
   used = {true, true, false}

   Return to the state current = {1}.

7. Second Choice at current = {1}: Select 2

   At i = 2:

   used[2] == false

   Choose 2.

   current = {1, 2}
   used = {true, false, true}

   Recursive Call:

   generatePermutations(nums, {1, 2}, used, result)

8. Select Remaining 1:

   At i = 0:

   used[0] == true -> Skip.

   At i = 1:

   used[1] == false

   Check duplicate condition:

   nums[1] == nums[0] -> true
   used[0] == false -> false

   Therefore, select the second 1.

   current = {1, 2, 1}
   used = {true, true, true}

   Base Case reached.

   Store {1, 2, 1} in result.

   Return and undo the selected 1.

9. Complete First-Level Branch:

   Both valid branches beginning with the first 1
   have been explored:

   {1, 1, 2}
   {1, 2, 1}

   Remove the first 1.

   current = {}
   used = {false, false, false}

10. Same-Level Duplicate Skipping:

    At the initial recursion level, the loop reaches i = 1.

    Check:

    i > 0                  -> true
    nums[1] == nums[0]     -> true
    used[0] == false       -> true

    All conditions are true.

    Therefore, skip the second 1.

    Why?

    Choosing the second 1 as the first element would
    generate the same value-based permutations as choosing
    the first 1 as the first element.

11. Third Choice: Select 2

    At i = 2:

    used[2] == false

    Choose 2.

    current = {2}
    used = {false, false, true}

    Recursive Call:

    generatePermutations(nums, {2}, used, result)

12. Select the First 1:

    At i = 0:

    used[0] == false

    Choose 1.

    current = {2, 1}
    used = {true, false, true}

13. Select the Second 1:

    At i = 1:

    used[1] == false

    Check duplicate condition:

    nums[1] == nums[0] -> true
    used[0] == false -> false

    Therefore, the second 1 is allowed.

    current = {2, 1, 1}
    used = {true, true, true}

    Base Case reached.

    Store {2, 1, 1} in result.

14. Final Backtracking:

    All branches have been explored.

    Every selected element is removed.
    Every used flag is restored.

    Final current = {}
    Final used = {false, false, false}

Final Output:

{ 1 1 2 }
{ 1 2 1 }
{ 2 1 1 }

Return Journey:

generatePermutations(current = {1, 1, 2})
    Base Case -> Store {1, 1, 2} -> Return

generatePermutations(current = {1, 1})
    Remaining choices completed -> Return

generatePermutations(current = {1, 2, 1})
    Base Case -> Store {1, 2, 1} -> Return

generatePermutations(current = {1, 2})
    Remaining choices completed -> Return

generatePermutations(current = {1})
    All valid branches completed -> Return

generatePermutations(current = {})
    Skip duplicate choice at i = 1

generatePermutations(current = {2, 1, 1})
    Base Case -> Store {2, 1, 1} -> Return

generatePermutations(current = {2, 1})
    Remaining choices completed -> Return

generatePermutations(current = {2})
    Remaining choices completed -> Return

generatePermutations(current = {})
    All unique permutations generated -> Return

Time Complexity:
O(N * N!)

Explanation:
1. Sorting takes O(N log N) time.
2. In the worst case, all elements are distinct.
3. In that case, the algorithm explores N! permutations.
4. Every completed permutation contains N elements.
5. Copying every permutation into result takes O(N * N!) time.
6. Therefore, the worst-case total time complexity is
   O(N * N!).

Auxiliary Space Complexity:
O(N)

Explanation:
1. Maximum recursion depth is N + 1 calls.
2. current stores at most N elements.
3. used stores N boolean values.
4. The recursion stack and these working structures
   require O(N) auxiliary space.
5. The sorting implementation may also use additional
   implementation-dependent stack space.

Output Space Complexity:
O(U * N)

Where:
U = Number of unique permutations.

Explanation:
1. The result vector stores U unique permutations.
2. Every permutation contains N elements.
3. Therefore, output storage requires O(U * N) space.

For all distinct elements:
U = N!

For duplicate elements with frequencies f1, f2, ...:
U = N! / (f1! * f2! * ...)

Important Observations:

1. This problem uses Permutation Recursion with Duplicate Handling.

2. The recursive state consists of:
   nums, current, used and result.

3. Sorting is necessary for this adjacent-duplicate
   skipping technique.

4. Sorting places equal elements next to each other.

5. The base case is:
   current.size() == nums.size()

6. The used array tracks selected indices, not unique values.

7. The duplicate skipping condition is:

   i > 0 &&
   nums[i] == nums[i - 1] &&
   used[i - 1] == false

8. i > 0 ensures that a previous index exists.

9. nums[i] == nums[i - 1] identifies equal adjacent elements.

10. used[i - 1] == false means the previous equal element
    has not been selected in the current recursion path.

11. The condition prevents choosing duplicate values
    as alternative choices at the same recursion level.

12. It does not prevent selecting equal values at
    different recursion levels.

13. If the previous duplicate is already used,
    the current duplicate can be selected.

14. This is why {1, 1, 2} remains a valid permutation.

15. push_back(nums[i]) performs the Choose operation.

16. The recursive call performs the Explore operation.

17. pop_back() and used[i] = false perform the Undo operation.

18. Both current and used must be restored after every branch.

19. The input array is passed as a const reference to
    the recursive function because it is not modified there.

20. main() sorts the array before calling recursion.
    The LeetCode method can sort its local nums parameter.

21. If all elements are distinct, the output count is N!.

22. If all elements are equal, only one unique permutation exists.

23. For an array with frequencies f1, f2, ...,
    the number of unique permutations is:

    N! / (f1! * f2! * ...)

24. The order of output depends on sorted input and
    the order of choices explored by the loop.

25. This duplicate-skipping technique is different from
    using a set to remove duplicate answers afterward.

26. We avoid generating redundant branches instead of
    generating everything and filtering duplicates later.

27. This technique is useful in:
    Permutations II,
    Combination Sum II,
    Subsets II,
    and other duplicate-handling recursion problems.

28. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.

29. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    permuteUnique() method, not this driver code.
*/
