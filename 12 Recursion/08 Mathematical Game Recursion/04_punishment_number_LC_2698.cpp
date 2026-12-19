
#include <iostream>
#include <string>
using namespace std;

class Solution
{
private:
    // Check whether the string can be partitioned
    // so that the sum of its groups equals target.
    bool canPartition(const string &s, int index, int currentSum, int target)
    {
        // Base case:
        // All digits have been processed.
        if (index == s.length())
        {
            return currentSum == target;
        }

        // Pruning:
        // Sum cannot decrease because all groups
        // represent non-negative integers.
        if (currentSum > target)
        {
            return false;
        }

        long long number = 0;

        // Try every possible next substring.
        for (int end = index; end < s.length(); end++)
        {
            // Extend the current number by one digit.
            number = number * 10 + (s[end] - '0');

            // This choice already exceeds the target.
            // Extending the substring cannot reduce it.
            if (currentSum + number > target)
            {
                break;
            }

            // Explore the remaining digits.
            if (canPartition(
                    s,
                    end + 1,
                    currentSum + static_cast<int>(number),
                    target))
            {
                // One valid partition is sufficient.
                return true;
            }
        }

        // No partition from this state works.
        return false;
    }

public:
    int punishmentNumber(int n)
    {
        long long answer = 0;

        // Check every integer from 1 to n.
        for (int i = 1; i <= n; i++)
        {
            int square = i * i;

            // Convert square into a decimal string.
            string s = to_string(square);

            // Check whether any valid partition exists.
            if (canPartition(s, 0, 0, i))
            {
                answer += square;
            }
        }

        return static_cast<int>(answer);
    }
};

int main()
{
    Solution solution;

    int n;

    cout << "Enter n: ";
    cin >> n;

    if (n < 1 || n > 1000)
    {
        cout << "Enter n between 1 and 1000.\n";
        return 0;
    }

    cout << "Punishment Number: "
         << solution.punishmentNumber(n) << '\n';

    return 0;
}

/*
THEORY: PUNISHMENT NUMBER (LC 2698)

1. Problem:
   For each i from 1 to n:
   - Calculate i * i.
   - Convert the square into a string.
   - Partition it into contiguous substrings.
   - Check whether their integer sum equals i.
   - If yes, add i * i to the answer.

2. Recursive state:
   index:
       Next unprocessed digit.

   currentSum:
       Sum of selected groups.

   target:
       Original integer i.

3. Base case:
   index == s.length()
   Return currentSum == target.

4. Choices:
   Select every possible substring starting
   at the current index.

5. Recursive transition:
   canPartition(
       s,
       end + 1,
       currentSum + number,
       target
   )

6. Pruning:
   currentSum > target -> false.

   currentSum + number > target -> break.

7. Early success:
   Return true as soon as one valid
   partition is found.

8. Important distinction:
   Leading zeros are allowed in substring
   partitions here. For example, "00" has
   integer value 0. Do not apply the
   IP-address leading-zero restriction.

9. Complexity:
   Let d = number of digits in i * i.

   Per number:
       Worst-case time: O(2^d)
       Recursion stack: O(d)

   Overall:
       O(n * 2^d), where d is the
       maximum number of digits in n * n.

10. Core recursion lessons:
    - String partitioning.
    - Loop-based recursive choices.
    - State design.
    - Mathematical target.
    - Pruning.
    - Early termination.
*/
