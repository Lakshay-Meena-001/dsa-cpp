
/*
Question:
Generate all possible letter combinations that a given
phone number could represent using recursion.

Input:
digits = "23"

Output:
ad
ae
af
bd
be
bf
cd
ce
cf

Approach:
1. Create a mapping between digits and their corresponding letters.
2. Start recursion from index 0 with an empty current string.
3. If index == digits.size(), store the completed combination.
4. Convert the current digit character into an integer.
5. Get all possible letters corresponding to that digit.
6. Iterate through every available letter.
7. Add the selected letter to current using push_back().
8. Recursively process the next digit using index + 1.
9. After returning, remove the selected letter using pop_back().
10. Continue until all possible combinations have been generated.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Generates all possible letter combinations using backtracking.
void generateCombinations(const string &digits, int index, string &current, vector<string> &result, const vector<string> &mapping)
{
    // Base Case:
    // All digits have been processed.
    if (index == digits.size())
    {
        // Store the complete letter combination.
        result.push_back(current);
        return;
    }

    // Convert the current digit character into an integer.
    int digit = digits[index] - '0';

    // Get all letters corresponding to the current digit.
    string letters = mapping[digit];

    // Explore every possible letter for the current digit.
    for (char ch : letters)
    {
        // Choose:
        // Add the selected letter to the current combination.
        current.push_back(ch);

        // Explore:
        // Process the next digit recursively.
        generateCombinations(digits, index + 1, current, result, mapping);

        // Undo:
        // Remove the selected letter to restore the previous state.
        current.pop_back();
    }
}

int main()
{
    string digits = "23";

    // Phone keypad digit-to-letter mapping.
    vector<string> mapping = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    // Stores the combination currently being generated.
    string current;

    // Stores all generated combinations.
    vector<string> result;

    // Handle empty input separately.
    if (!digits.empty())
    {
        // Initial Recursive Call:
        // Start from the first digit with an empty combination.
        generateCombinations(digits, 0, current, result, mapping);
    }

    // Print all generated combinations.
    cout << "All Letter Combinations:" << endl;

    for (const string &combination : result)
    {
        cout << combination << endl;
    }

    return 0;
}

/*
Pattern Used:
Multiple Choice Recursion
Constraint-Based Generation
Backtracking
Choose -> Explore -> Undo
Index as State
String Construction
Cartesian Product Generation
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
digits = "23"

Phone Mapping:
2 -> abc
3 -> def

Initial State:
index = 0
current = ""
result = {}

Initial Call:
generateCombinations("23", 0, "", result, mapping)

Downward Journey:

                         index = 0
                         current = ""
                              |
                       Digit = '2'
                       Letters = "abc"
                      /      |      \
                     a       b       c
                     |       |       |
                  index=1 index=1 index=1
                  "a"     "b"     "c"
                    |       |       |
              Digit='3' Digit='3' Digit='3'
              Letters=def Letters=def Letters=def
               / | \     / | \     / | \
              d  e  f   d  e  f   d  e  f
              |  |  |   |  |  |   |  |  |
             ad ae af  bd be bf  cd ce cf

Detailed Execution:

1. Initial Call:

   generateCombinations("23", 0, "", result, mapping)

   index = 0
   current = ""

2. Process First Digit:

   digits[0] = '2'

   Convert:
   '2' - '0' = 2

   letters = mapping[2]

   letters = "abc"

3. First Choice: Add 'a'

   current = "a"

   Recursive Call:

   generateCombinations("23", 1, "a", result, mapping)

4. Process Second Digit:

   digits[1] = '3'

   Convert:
   '3' - '0' = 3

   letters = mapping[3]

   letters = "def"

5. First Choice: Add 'd'

   current = "ad"

   Recursive Call:

   generateCombinations("23", 2, "ad", result, mapping)

6. Base Case:

   index == digits.size()

   2 == 2 -> true

   Store "ad" in result.

   Return.

7. Backtracking:

   Remove 'd' using pop_back().

   current = "a"

8. Second Choice: Add 'e'

   current = "ae"

   Recursive Call reaches the base case.

   Store "ae" in result.

   Return and remove 'e'.

   current = "a"

9. Third Choice: Add 'f'

   current = "af"

   Recursive Call reaches the base case.

   Store "af" in result.

   Return and remove 'f'.

   current = "a"

10. First Digit's 'a' Branch Completed:

    All letters of "def" have been explored.

    Return to the first digit's recursion level.

    Remove 'a' using pop_back().

    current = ""

11. Second Choice: Add 'b'

    current = "b"

    Process the second digit again.

    Its choices are:
    d -> "bd"
    e -> "be"
    f -> "bf"

    All three combinations are stored in result.

    After completing this branch, remove 'b'.

    current = ""

12. Third Choice: Add 'c'

    current = "c"

    Process the second digit again.

    Its choices are:
    d -> "cd"
    e -> "ce"
    f -> "cf"

    All three combinations are stored in result.

    After completing this branch, remove 'c'.

    current = ""

13. All Choices Completed:

    Every letter of the first digit has been explored.

    The initial recursive call returns.

Final Output:

ad
ae
af
bd
be
bf
cd
ce
cf

Return Journey:

The recursive function returns after exploring
all possible letters at every digit.

generateCombinations(index = 2, current = "ad")
    Base Case -> Store "ad" -> Return

generateCombinations(index = 2, current = "ae")
    Base Case -> Store "ae" -> Return

generateCombinations(index = 2, current = "af")
    Base Case -> Store "af" -> Return

generateCombinations(index = 1, current = "a")
    All letters of "def" explored -> Return

generateCombinations(index = 2, current = "bd")
    Base Case -> Store "bd" -> Return

generateCombinations(index = 2, current = "be")
    Base Case -> Store "be" -> Return

generateCombinations(index = 2, current = "bf")
    Base Case -> Store "bf" -> Return

generateCombinations(index = 1, current = "b")
    All letters of "def" explored -> Return

generateCombinations(index = 2, current = "cd")
    Base Case -> Store "cd" -> Return

generateCombinations(index = 2, current = "ce")
    Base Case -> Store "ce" -> Return

generateCombinations(index = 2, current = "cf")
    Base Case -> Store "cf" -> Return

generateCombinations(index = 1, current = "c")
    All letters of "def" explored -> Return

generateCombinations(index = 0, current = "")
    All choices completed -> Return

Time Complexity:
O(4^N * N)

Where:
N = Number of digits in the input.

Explanation:
1. Every digit from 2 to 9 maps to either 3 or 4 letters.
2. In the worst case, every digit maps to 4 letters.
3. Therefore, the maximum number of combinations is 4^N.
4. Every completed combination contains N characters.
5. Copying each completed string into result takes O(N).

Therefore, total time complexity is O(4^N * N).

Auxiliary Space Complexity:
O(N)

Explanation:
1. Every recursive call processes one digit.
2. Maximum recursion depth is N + 1 calls.
3. The current string stores at most N characters.
4. Both recursion stack and current string require O(N) space.
5. The mapping contains a fixed number of strings, so its
   space is constant with respect to N.

Output Space Complexity:
O(4^N * N)

Explanation:
1. In the worst case, every digit has 4 possible letters.
2. Total combinations can be 4^N.
3. Each combination contains N characters.
4. The result vector stores all generated combinations.

Important Observations:

1. This problem uses Multiple Choice Recursion.

2. The recursive state consists of:
   digits, index, current, result and mapping.

3. index represents the digit currently being processed.

4. index + 1 moves recursion to the next digit.

5. Each digit provides a set of possible choices.

6. Digit 2 maps to "abc".

7. Digit 7 maps to "pqrs".

8. Digit 9 maps to "wxyz".

9. The number of choices is not necessarily the same
   for every digit.

10. Digits 2, 3, 4, 5, 6 and 8 have 3 letters each.

11. Digits 7 and 9 have 4 letters each.

12. The base case is:
    index == digits.size()

13. At the base case, one complete combination has been generated.

14. The loop explores every possible letter corresponding
    to the current digit.

15. push_back(ch) performs the Choose operation.

16. The recursive call performs the Explore operation.

17. pop_back() performs the Undo operation.

18. Backtracking ensures that one digit's choice does not
    affect another sibling choice.

19. current and result are passed by reference to avoid
    unnecessary copying during recursive calls.

20. digits is passed as a const reference because the
    original input is not modified.

21. mapping is passed as a const reference because the
    phone keypad mapping is not modified.

22. The expression digits[index] - '0' converts a digit
    character into its integer value.

23. For example:
    '5' - '0' = 5

24. Every generated combination contains exactly N letters,
    where N is the number of input digits.

25. If the input is "23", total combinations are:
    3 * 3 = 9

26. If the input is "79", total combinations are:
    4 * 4 = 16

27. In general, the number of combinations is the product
    of the number of letters mapped to each input digit.

28. The worst-case number of combinations is 4^N.

29. This is a Cartesian Product:
    Every choice from one digit is combined with every
    choice from the remaining digits.

30. For an empty input, LeetCode expects an empty result.
    That is why main() checks digits.empty() before
    making the initial recursive call.

31. This problem differs from Generate Parentheses.

    Generate Parentheses:
    Choices are controlled by validity constraints.

    Letter Combinations:
    Choices come from the mapping of the current digit.

32. Both problems use the same fundamental structure:
    Choose -> Explore -> Undo.

33. This pattern is useful in:
    Letter Combinations,
    Permutations,
    Combination Generation,
    Word Generation,
    and other multiple-choice recursive problems.

34. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.

35. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    letterCombinations() method, not this driver code.
*/
