
#include <bits/stdc++.h>
using namespace std;

/*
        LEETCODE 150: EVALUATE REVERSE POLISH NOTATION

    PROBLEM:
        Given an array of strings representing an expression
        in Reverse Polish Notation (Postfix), evaluate it.

    EXAMPLE:

        tokens = {"2", "1", "+", "3", "*"}

        Expression:
            (2 + 1) * 3

        Answer:
            9


        1. UNDERSTANDING THE PROBLEM

    Reverse Polish Notation (RPN) is also called Postfix.

    In Postfix:
        Operator comes AFTER its operands.

    Examples:

        Infix  : 2 + 3
        Postfix: 2 3 +

        Infix  : 2 + 3 * 4
        Postfix: 2 3 4 * +

    Important:
        Postfix already defines the order of operations.

        Therefore:
            We do not need operator precedence.
            We do not need parentheses.
            We do not need Infix-to-Postfix conversion.

        We can directly evaluate using a STACK.


        2. CONSTRAINTS AND OBSERVATIONS

    - Tokens can contain positive integers.
    - Tokens can contain negative integers.
    - Supported operators:
          +, -, *, /

    - Division truncates toward zero.
    - The given expression is guaranteed to be valid.
    - Division by zero will not occur.
    - Intermediate and final results fit in 32-bit integer range.


        3. INTUITION

    We use a stack to store operands and intermediate results.

    RULES:

    CASE 1: Operand

        If current token is a number:

            Push it into the stack.

    CASE 2: Operator

        If current token is an operator:

            First pop  = RIGHT operand.
            Second pop = LEFT operand.

            Calculate:

                left operator right

            Push the result back into the stack.

    WHY FIRST POP IS RIGHT?

        Example:

            Postfix: 10 5 -

        Stack before '-':
            [10, 5]

        First pop:
            right = 5

        Second pop:
            left = 10

        Calculation:
            10 - 5 = 5

        If we reverse the operands:
            5 - 10 = -5

        That would be incorrect.


        4. ALGORITHM

        1. Create an empty stack.
        2. Traverse tokens from LEFT TO RIGHT.
        3. If token is a number:
               Convert to integer.
               Push into stack.
        4. Otherwise:
               Pop right operand.
               Pop left operand.
               Apply operator.
               Push result.
        5. At the end:
               Return stack top.


        5. HELPER FUNCTION: CHECK OPERATOR

        We use this function to identify operators.

*/


// STEP 1: Check whether token is an operator

bool isOperator(const string& token) {

    return token == "+" ||
           token == "-" ||
           token == "*" ||
           token == "/";
}


/*
        6. HELPER FUNCTION: APPLY OPERATION

        Inputs:
            left  -> First operand.
            right -> Second operand.
            op    -> Operator.

        Output:
            Result of operation.

        IMPORTANT:
            Division follows C++ integer division.

            Example:
                -7 / 2 = -3

            It truncates toward zero.
*/


// STEP 2: Apply arithmetic operation

long long applyOperation(
    long long left,
    long long right,
    const string& op
) {

    if (op == "+") {

        return left + right;
    }

    else if (op == "-") {

        return left - right;
    }

    else if (op == "*") {

        return left * right;
    }

    else if (op == "/") {

        return left / right;
    }

    return 0;
}


/*
        7. OPTIMAL SOLUTION: STACK

        Time Complexity:
            O(N)

            Every token is processed exactly once.

        Space Complexity:
            O(N)

            Stack can contain O(N) operands in the worst case.

*/


// STEP 3: Evaluate RPN

int evaluateRPN(vector<string>& tokens) {

    // Stack stores operands and intermediate results.
    stack<long long> st;


    // Traverse expression from LEFT TO RIGHT.
    for (const string& token : tokens) {


        // CASE 1: NUMBER / OPERAND

        if (!isOperator(token)) {

            /*
                stoll() converts string to long long.

                Supports:
                    "10"
                    "123"
                    "-7"
                    "-100"

                Negative operands are directly supported.
            */

            long long number = stoll(token);

            st.push(number);
        }


        // CASE 2: OPERATOR

        else {

            /*
                IMPORTANT POP ORDER:

                First pop:
                    RIGHT operand.

                Second pop:
                    LEFT operand.

                Example:

                    Stack = [10, 5]

                    right = 5
                    left  = 10

                    10 - 5 = 5
            */

            long long right = st.top();
            st.pop();

            long long left = st.top();
            st.pop();


            // Apply the operation.
            long long result =
                applyOperation(left, right, token);


            // Push intermediate result.
            st.push(result);
        }
    }


    /*
            8. FINAL ANSWER

        Valid RPN expression guarantees that exactly
        one result remains in the stack.
    */

    return static_cast<int>(st.top());
}


/*
        9. DRIVER CODE

        LeetCode normally expects only class Solution.

        Here we provide main() so that this file can be
        compiled and executed independently in VS Code.
*/


int main() {

    // Test Case 1
    vector<string> tokens = {
        "2", "1", "+", "3", "*"
    };

    cout << "Input: ";

    for (const string& token : tokens) {

        cout << token << " ";
    }

    cout << endl;


    int answer = evaluateRPN(tokens);

    cout << "Output: " << answer << endl;


    // Test Case 2
    vector<string> tokens2 = {
        "4", "13", "5", "/", "+"
    };

    cout << "\nInput: ";

    for (const string& token : tokens2) {

        cout << token << " ";
    }

    cout << endl;

    cout << "Output: "
         << evaluateRPN(tokens2)
         << endl;


    // Test Case 3: Negative division
    vector<string> tokens3 = {
        "-7", "2", "/"
    };

    cout << "\nInput: ";

    for (const string& token : tokens3) {

        cout << token << " ";
    }

    cout << endl;

    cout << "Output: "
         << evaluateRPN(tokens3)
         << endl;


    return 0;
}


/*
        10. EXPECTED OUTPUT

    Input: 2 1 + 3 *
    Output: 9

    Input: 4 13 5 / +
    Output: 6

    Input: -7 2 /
    Output: -3


        11. DETAILED DRY RUN

    Input:

        2 1 + 3 *

    Initial Stack:
        []

    TOKEN = 2

        Operand found.

        Push 2.

        Stack:
            [2]


    TOKEN = 1

        Operand found.

        Push 1.

        Stack:
            [2, 1]


    TOKEN = +

        Operator found.

        right = 1
        left  = 2

        result = 2 + 1 = 3

        Push 3.

        Stack:
            [3]


    TOKEN = 3

        Operand found.

        Push 3.

        Stack:
            [3, 3]


    TOKEN = *

        Operator found.

        right = 3
        left  = 3

        result = 3 * 3 = 9

        Push 9.

        Stack:
            [9]


    END:

        Stack top = 9.

        Final Answer = 9.


        12. COMPLEXITY DERIVATION

        Let N = number of tokens.

        TIME:

            One traversal:
                O(N)

            Every token is processed once.

            Push:
                O(1)

            Pop:
                O(1)

            Arithmetic:
                O(1)

            Total:
                O(N)


        SPACE:

            Stack stores intermediate operands.

            Worst case:
                All operands may be pushed before
                any operator is encountered.

            Maximum stack size:
                O(N)

            Total auxiliary space:
                O(N)


        13. COMMON INTERVIEW MISTAKES

        1. Wrong pop order.

        2. Calculating right - left instead of left - right.

        3. Scanning Postfix from right to left.

        4. Using floating-point division.

        5. Forgetting that negative tokens are valid numbers.

        6. Not pushing intermediate results.

        7. Using floor() instead of truncation toward zero.


        14. INTERVIEW EXPLANATION

        "Since the expression is given in Reverse Polish
         Notation, the order of operations is already encoded.

         I use a stack to evaluate the expression.

         I traverse the tokens from left to right.

         For an operand, I push it into the stack.

         For an operator, I pop the right operand first
         and then the left operand.

         I perform the operation in the correct order
         and push the intermediate result back.

         At the end, the stack contains the final answer.

         Time complexity is O(N), and auxiliary
         space complexity is O(N)."

        15. LEETCODE SUBMISSION VERSION

        The standalone program above is for learning
        and local execution.

        For LeetCode, use:

            class Solution {
            public:
                int evalRPN(vector<string>& tokens) {
                    ...
                }
            };

*/
