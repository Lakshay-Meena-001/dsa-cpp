
/*
Question:
Palindrome Partitioning (LeetCode 131)

Input:
A string s.

Output:
All possible partitions where every substring
is a palindrome.

Approach:
1. Start partitioning from index 0.
2. Try every possible substring starting
   from the current index.
3. Check whether the selected substring
   is a palindrome.
4. If palindrome:
   Choose the substring.
   Recursively partition the remaining string.
   Undo the selected substring.
5. When start reaches s.size(),
   store the completed partition.
6. Return all valid partitions.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution
{
private:
    // Check whether substring s[left...right] is palindrome
    bool isPalindrome(string &s, int left, int right)
    {
        while (left < right)
        {
            if (s[left] != s[right])
            {
                return false;
            }

            left++;
            right--;
        }

        return true;
    }

    // Generate all valid palindrome partitions
    void solve(int start, string &s, vector<string> &current, vector<vector<string>> &result)
    {
        // Step 1: Entire string has been partitioned
        if (start == s.size())
        {
            result.push_back(current);
            return;
        }

        // Step 2: Try every possible ending index
        for (int end = start; end < s.size(); end++)
        {
            // Step 3: Check whether selected substring is palindrome
            if (isPalindrome(s, start, end))
            {
                // Step 4: Choose
                string substring = s.substr(start, end - start + 1);

                current.push_back(substring);

                // Step 5: Explore remaining string
                solve(end + 1, s, current, result);

                // Step 6: Undo
                current.pop_back();
            }
        }
    }

public:
    vector<vector<string>> partition(string s)
    {
        vector<vector<string>> result;

        vector<string> current;

        // Start partitioning from index 0
        solve(0, s, current, result);

        return result;
    }
};

int main()
{
    string s = "aab";

    Solution solution;

    vector<vector<string>> result = solution.partition(s);

    cout << "Palindrome Partitions:" << endl;

    for (vector<string> &partition : result)
    {
        cout << "[ ";

        for (string &substring : partition)
        {
            cout << substring << " ";
        }

        cout << "]" << endl;
    }

    return 0;
}

/*
========================================================
THEORY AND COMPLETE DRY RUN
========================================================

1. PATTERN USED

   Recursion + Backtracking + String Partitioning

   We divide a string into smaller substrings.

   Every selected substring must be a palindrome.

   Choose:
       Select a palindrome substring.

   Explore:
       Recursively partition the remaining string.

   Undo:
       Remove the selected substring.

2. STATE DESIGN

   start:
       Beginning index of the remaining string.

   end:
       Ending index of the substring being considered.

   current:
       Stores the current partition.

   result:
       Stores all valid partitions.

   s:
       Original input string.

3. BASE CASE

   if (start == s.size())

   This means no characters remain.

   The current partition is complete.

   Store current in result.

4. INPUT

   s = "aab"

   Indices:

       a   a   b
       0   1   2

   Initially:

       start = 0
       current = {}
       result = {}

5. DOWNWARD JOURNEY

   Call 1:

       solve(0)

       Current remaining string = "aab"

       Try end = 0.

       Substring = "a"

       isPalindrome(0, 0) = true.

       Choose "a".

       current = {"a"}

       Explore:

           solve(1)

   Call 2:

       solve(1)

       Current remaining string = "ab"

       Try end = 1.

       Substring = "a"

       Palindrome = true.

       Choose "a".

       current = {"a", "a"}

       Explore:

           solve(2)

   Call 3:

       solve(2)

       Current remaining string = "b"

       Try end = 2.

       Substring = "b"

       Palindrome = true.

       Choose "b".

       current = {"a", "a", "b"}

       Explore:

           solve(3)

   Call 4:

       solve(3)

       start == s.size()

       Store:

           {"a", "a", "b"}

       Return.

6. FIRST RETURN JOURNEY

   Return to solve(2).

       Undo "b".

       current = {"a", "a"}

       Loop at start = 2 is complete.

       Return to solve(1).

   Return to solve(1).

       Undo second "a".

       current = {"a"}

       Try next end = 2.

       Substring = "ab"

       isPalindrome(1, 2) = false.

       Reject this choice.

       No recursive call.

       Return to solve(0).

7. EXPLORE SECOND CHOICE AT START

   Return to solve(0).

       Undo first "a".

       current = {}

       Try end = 1.

       Substring = "aa"

       isPalindrome(0, 1) = true.

       Choose "aa".

       current = {"aa"}

       Explore:

           solve(2)

   Call:

       solve(2)

       Substring = "b".

       Palindrome = true.

       Choose "b".

       current = {"aa", "b"}

       Explore:

           solve(3)

   Call:

       solve(3)

       Base case reached.

       Store:

           {"aa", "b"}

       Return.

8. SECOND RETURN JOURNEY

   Return to solve(2).

       Undo "b".

       current = {"aa"}

       Return to solve(0).

   Return to solve(0).

       Undo "aa".

       current = {}

       Try end = 2.

       Substring = "aab"

       Palindrome = false.

       Reject this choice.

       All choices are complete.

       Return.

9. COMPLETE RECURSION TREE

                  solve(0)
                 /        \
              "a"          "aa"
               |              |
            solve(1)        solve(2)
             /    \            |
           "a"   "ab"         "b"
            |    invalid       |
         solve(2)            solve(3)
            |                  |
           "b"              Store
            |              {"aa","b"}
         solve(3)
            |
          Store
       {"a","a","b"}

10. FINAL OUTPUT

    [
        ["a", "a", "b"],
        ["aa", "b"]
    ]

11. TIME COMPLEXITY

    Let:

        N = length of input string.

    Number of possible partition arrangements:

        2^(N-1)

    Why?

        There are N-1 gaps between N characters.

        Every gap has two possibilities:

            Partition here.
            Do not partition here.

        Therefore:

            2^(N-1)

    At each recursive state, we may check
    multiple substrings.

    Each palindrome check takes O(N)
    in the worst case.

    A conservative upper bound for the
    implementation above is:

        O(N^2 * 2^N)

    This includes repeated palindrome checks.

    This is not the only possible complexity
    bound. Precomputing palindrome information
    can reduce repeated checking.

12. AUXILIARY SPACE COMPLEXITY

    Maximum recursion depth:

        O(N)

    Current partition storage:

        O(N)

    Therefore:

        O(N)

    Auxiliary space excluding the output.

13. OUTPUT SPACE COMPLEXITY

    Maximum number of partitions:

        2^(N-1)

    Each partition can contain up to N
    substrings.

    Total output storage upper bound:

        O(N * 2^N)

14. IMPORTANT OBSERVATIONS

    1. Partitioning problems involve deciding
       where to cut the input.

    2. The start index represents the
       unprocessed portion of the string.

    3. The end index represents the current
       substring's ending position.

    4. Every possible ending index is
       considered.

    5. Only palindrome substrings are chosen.

    6. Invalid substrings are rejected
       without making a recursive call.

    7. end + 1 represents the next
       unprocessed character.

    8. current stores the decisions made
       along the current recursion path.

    9. The base case stores one complete
       partition.

    10. Backtracking removes the last
        selected substring.

    11. Different partitions may contain
        different numbers of substrings.

    12. We must return all valid partitions,
        not just the first one.

    13. The number of possible partitions
        grows exponentially.

    14. Palindrome checking is a separate
        responsibility from partition generation.

    15. This same partitioning framework
        appears in several string problems.

========================================================
END OF THEORY
========================================================
*/
