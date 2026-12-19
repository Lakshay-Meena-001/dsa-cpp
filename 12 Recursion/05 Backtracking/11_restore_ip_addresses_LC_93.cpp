
/*
Question:
Restore IP Addresses (LeetCode 93)

Input:
A string containing digits.

Output:
All valid IPv4 addresses that can be
constructed using the entire input string.

Approach:
1. Start from index 0 with zero segments.
2. Generate segments of length 1, 2 or 3.
3. Reject segments with leading zeros.
4. Reject segments whose value exceeds 255.
5. Choose a valid segment.
6. Recursively process the remaining digits.
7. Undo the selected segment and separator.
8. When exactly four segments are created,
   store the address only if all digits are consumed.
9. Use remaining-digit constraints for pruning.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution
{
private:
    void solve(string &s, int index, int parts, string &current, vector<string> &result)
    {
        // Step 1: All four segments have been created
        if (parts == 4)
        {
            // Store only if the complete string is consumed
            if (index == s.size())
            {
                result.push_back(current);
            }

            return;
        }

        // Step 2: Calculate remaining requirements
        int remainingDigits = s.size() - index;
        int remainingParts = 4 - parts;

        // Step 3: Prune impossible states
        if (remainingDigits < remainingParts || remainingDigits > 3 * remainingParts)
        {
            return;
        }

        // Step 4: Try segment lengths 1, 2 and 3
        for (int length = 1; length <= 3; length++)
        {
            // Cannot go beyond the string
            if (index + length > s.size())
            {
                break;
            }

            // Step 5: Leading zero check
            if (length > 1 && s[index] == '0')
            {
                break;
            }

            // Step 6: Extract candidate segment
            string segment = s.substr(index, length);

            int value = stoi(segment);

            // Step 7: Segment must not exceed 255
            if (value > 255)
            {
                break;
            }

            // Step 8: Choose
            int oldSize = current.size();

            current += segment;

            // Add separator between segments
            if (parts < 3)
            {
                current += '.';
            }

            // Step 9: Explore remaining digits
            solve(s, index + length, parts + 1, current, result);

            // Step 10: Undo
            current.resize(oldSize);
        }
    }

public:
    vector<string> restoreIpAddresses(string s)
    {
        vector<string> result;

        // A valid address needs at least 4
        // and at most 12 digits.
        if (s.size() < 4 || s.size() > 12)
        {
            return result;
        }

        string current = "";

        // Start from index 0 with zero segments
        solve(s, 0, 0, current, result);

        return result;
    }
};

int main()
{
    string s = "25525511135";

    Solution solution;

    vector<string> result = solution.restoreIpAddresses(s);

    cout << "Valid IP Addresses:" << endl;

    for (string &address : result)
    {
        cout << address << endl;
    }

    return 0;
}

/*
THEORY AND COMPLETE DRY RUN

1. PATTERN USED

   Recursion + Backtracking + String Partitioning
   + Constraint Pruning

   We divide the input string into exactly
   four valid IP segments.

   Choose:
       Select a valid segment.

   Explore:
       Recursively process remaining digits.

   Undo:
       Restore the current IP string.

2. STATE DESIGN

   index:
       Next unprocessed character.

   parts:
       Number of segments already selected.

   current:
       Current IP address under construction.

   result:
       All valid IP addresses.

   s:
       Original digit string.

3. BASE CASE

   if (parts == 4)

       Four segments have been created.

       If index == s.size():

           Store current address.

       Otherwise:

           Reject because unused digits remain.

       Return.

4. IMPORTANT CONSTRAINTS

   Each segment:

       Minimum value = 0
       Maximum value = 255
       Maximum length = 3

   Leading zeros:

       "0"   -> Valid
       "00"  -> Invalid
       "01"  -> Invalid
       "007" -> Invalid

   Exactly four segments are required.

5. PRUNING CONDITION

   remainingParts = 4 - parts

   remainingDigits = s.size() - index

   Every remaining segment needs
   at least one digit and at most
   three digits.

   Therefore:

       remainingParts <= remainingDigits

       remainingDigits <= 3 * remainingParts

   If either condition fails,
   return immediately.

6. DRY RUN

   Input:

       s = "25525511135"

   Initially:

       index = 0
       parts = 0
       current = ""

   First segment choices:

       "2"
       "25"
       "255"

   All three are valid segments.

   We explore them in this order.

7. DOWNWARD JOURNEY: FIRST CHOICE

   Choose:

       "2"

       current = "2."
       index = 1
       parts = 1

   Remaining digits:

       "5525511135"

   Remaining parts:

       3

   Try next segments:

       "5"
       "55"
       "552"

   "5" and "55" are valid.
   "552" exceeds 255 and is rejected.

   The recursion continues through these
   choices, testing each possible
   combination of four segments.

   A completed address is stored only
   when all original digits are consumed.

8. SECOND CHOICE

   Return to the first call.

   Undo "2".

       current = ""

   Choose:

       "25"

       current = "25."
       index = 2
       parts = 1

   Remaining digits:

       "525511135"

   Continue exploring valid segments.

   Invalid segments are rejected
   immediately.

9. THIRD CHOICE

   Return to the first call.

   Undo "25".

       current = ""

   Choose:

       "255"

       current = "255."
       index = 3
       parts = 1

   Remaining digits:

       "25511135"

   Choose second segment:

       "255"

       current = "255.255."
       index = 6
       parts = 2

   Remaining digits:

       "11135"

   Third segment choices include:

       "1"
       "11"
       "111"

   Consider third segment = "11".

       current = "255.255.11."
       index = 8
       parts = 3

   Remaining digits:

       "135"

   Fourth segment choices:

       "1"
       "13"
       "135"

   Choose "135".

       current = "255.255.11.135"
       index = 11
       parts = 4

   Base case:

       parts == 4
       index == s.size()

   Store:

       "255.255.11.135"

10. ANOTHER VALID ADDRESS

    Backtrack to the third segment.

    Undo "11".

    Choose "111".

        current = "255.255.111."
        index = 9
        parts = 3

    Remaining digits:

        "35"

    Choose "35".

        current = "255.255.111.35"
        index = 11
        parts = 4

    Base case satisfied.

    Store:

        "255.255.111.35"

11. RETURN JOURNEY

    Every recursive call returns to
    the previous decision point.

    current.resize(oldSize) restores
    the IP address to its previous state.

    The loop then tries the next
    possible segment length.

    This continues until all choices
    have been explored.

12. FINAL OUTPUT

    255.255.11.135
    255.255.111.35

13. TIME COMPLEXITY

    There are exactly four segments.

    Every segment has at most three
    possible lengths.

    Therefore, the search tree has
    at most:

        3 * 3 * 3 * 3 = 81

    candidate combinations before pruning.

    Constructing and storing a candidate
    involves at most O(N) string work.

    General upper bound:

        O(3^4 * N + P * N)

    where:

        N = input length
        P = number of valid IP addresses

    Since a valid input has N <= 12,
    the search depth and branching are
    bounded by constants.

    The problem has a small, bounded search
    space.

14. AUXILIARY SPACE COMPLEXITY

    Maximum recursion depth:

        O(4) = O(1)

    Current IP string:

        O(N)

    Therefore:

        O(N) auxiliary space.

15. OUTPUT SPACE COMPLEXITY

    If P valid addresses are generated
    and each address contains O(N) characters:

        O(P * N)

16. IMPORTANT OBSERVATIONS

    1. This is another string partitioning
       problem.

    2. Unlike Palindrome Partitioning,
       exactly four segments are required.

    3. Each segment has a maximum length
       of three.

    4. Each segment must have value <= 255.

    5. Leading zeros are not allowed
       except for the segment "0".

    6. The complete input string must
       be consumed.

    7. index represents the next
       unprocessed character.

    8. parts represents the number
       of selected segments.

    9. index + length moves the recursion
       to the next unprocessed character.

    10. The current string contains
        the partial IP address.

    11. current.resize(oldSize) restores
        both the segment and its separator.

    12. Remaining-digit pruning prevents
        impossible states from expanding.

    13. break is useful when longer
        candidates cannot become valid
        due to the current prefix.

    14. This problem demonstrates how
        constraints reduce a search space.

    15. A good backtracking solution
        does not blindly explore every
        possible choice.

    16. It rejects invalid choices
        as early as possible.

END OF THEORY
*/
