
#include <bits/stdc++.h>
using namespace std;

/*
    ============================================================
             INFIX EXPRESSION EVALUATION USING TWO STACKS
    ============================================================

    INFIX:
        Operators are placed between operands.

        Example:
            2 + 3 * 4

    TWO STACKS:
        1. values -> stores numbers and intermediate results.
        2. ops    -> stores operators and opening parentheses.

    ALGORITHM:
        Scan expression from LEFT TO RIGHT.

        1. Digit:
           Read the complete number and push into values.

        2. '(':
           Push into ops.

        3. ')':
           Evaluate operators until '(' is found.
           Remove '('.

        4. Operator:
           While ops.top() has greater or equal precedence:
               Evaluate the pending operator.
           Push current operator.

        5. End:
           Evaluate all remaining operators.

        6. Exactly one value must remain.

    SUPPORTED:
        +, -, *, /, %
        Parentheses
        Multi-digit non-negative integer literals

    NOT SUPPORTED:
        Unary minus / unary plus
        Exponentiation
        Floating-point literals
        Implicit multiplication: 2(3)
        Overflow checking

    INTEGER DIVISION:
        7 / 2 = 3
*/

// ------------------------------------------------------------
// STEP 1: Check whether a character is an operator
// ------------------------------------------------------------

bool isOperator(char ch)
{

    return ch == '+' ||
           ch == '-' ||
           ch == '*' ||
           ch == '/' ||
           ch == '%';
}

// ------------------------------------------------------------
// STEP 2: Return operator precedence
// ------------------------------------------------------------

int precedence(char op)
{

    if (op == '*' || op == '/' || op == '%')
    {
        return 2;
    }

    if (op == '+' || op == '-')
    {
        return 1;
    }

    return -1;
}

// ------------------------------------------------------------
// STEP 3: Perform arithmetic operation
// ------------------------------------------------------------

bool applyOperation(
    long long left,
    long long right,
    char op,
    long long &result)
{

    if (op == '+')
    {
        result = left + right;
    }

    else if (op == '-')
    {
        result = left - right;
    }

    else if (op == '*')
    {
        result = left * right;
    }

    else if (op == '/')
    {

        if (right == 0)
        {
            return false;
        }

        result = left / right;
    }

    else if (op == '%')
    {

        if (right == 0)
        {
            return false;
        }

        result = left % right;
    }

    else
    {
        return false;
    }

    return true;
}

// ------------------------------------------------------------
// STEP 4: Evaluate the operator at the top of ops stack
// ------------------------------------------------------------

bool evaluateTop(
    stack<long long> &values,
    stack<char> &ops)
{

    // We need two operands.
    if (values.size() < 2 || ops.empty())
    {
        return false;
    }

    // Operator is at the top.
    char op = ops.top();
    ops.pop();

    /*
        Stack is LIFO.

        First pop  = RIGHT operand.
        Second pop = LEFT operand.

        Example:
            10 - 4

        Stack top is 4.

        right = 4
        left  = 10

        result = 10 - 4 = 6
    */

    long long right = values.top();
    values.pop();

    long long left = values.top();
    values.pop();

    long long result;

    if (!applyOperation(left, right, op, result))
    {
        return false;
    }

    // Push intermediate result.
    values.push(result);

    return true;
}

// ------------------------------------------------------------
// STEP 5: Main infix evaluation function
// ------------------------------------------------------------

bool evaluateInfix(
    const string &expression,
    long long &answer)
{

    stack<long long> values;
    stack<char> ops;

    // Whether the next meaningful token must be an operand.
    bool expectOperand = true;

    int n = expression.size();

    // Empty expression is invalid.
    if (n == 0)
    {
        return false;
    }

    for (int i = 0; i < n; i++)
    {

        char ch = expression[i];

        // CASE 1: Ignore whitespace.
        if (isspace(static_cast<unsigned char>(ch)))
        {
            continue;
        }

        // CASE 2: Read a complete integer.
        if (isdigit(static_cast<unsigned char>(ch)))
        {

            // Two operands cannot appear consecutively.
            if (!expectOperand)
            {
                return false;
            }

            long long number = 0;

            /*
                Multi-digit number parsing.

                Example:
                    123

                Read:
                    1 -> 12 -> 123

                No need to process each digit as a separate operand.
            */

            while (
                i < n &&
                isdigit(static_cast<unsigned char>(expression[i])))
            {

                int digit = expression[i] - '0';

                number = number * 10 + digit;

                i++;
            }

            // The loop increments i once beyond the number.
            i--;

            values.push(number);

            expectOperand = false;
        }

        // CASE 3: Opening parenthesis.
        else if (ch == '(')
        {

            // Implicit multiplication is not supported.
            if (!expectOperand)
            {
                return false;
            }

            ops.push(ch);

            expectOperand = true;
        }

        // CASE 4: Closing parenthesis.
        else if (ch == ')')
        {

            // Empty parentheses or missing operand.
            if (expectOperand)
            {
                return false;
            }

            // Evaluate until matching '('.
            while (!ops.empty() && ops.top() != '(')
            {

                if (!evaluateTop(values, ops))
                {
                    return false;
                }
            }

            // No matching '(' found.
            if (ops.empty())
            {
                return false;
            }

            // Remove '('.
            ops.pop();

            expectOperand = false;
        }

        // CASE 5: Operator.
        else if (isOperator(ch))
        {

            // An operator cannot appear where operand is expected.
            if (expectOperand)
            {
                return false;
            }

            /*
                LEFT ASSOCIATIVITY:

                While top operator has greater OR equal
                precedence than current operator,
                evaluate the top operator first.

                Stop at '('.
            */

            while (
                !ops.empty() &&
                ops.top() != '(' &&
                precedence(ops.top()) >= precedence(ch))
            {

                if (!evaluateTop(values, ops))
                {
                    return false;
                }
            }

            // Push current operator.
            ops.push(ch);

            expectOperand = true;
        }

        // CASE 6: Invalid character.
        else
        {

            return false;
        }
    }

    // Expression cannot end while expecting an operand.
    if (expectOperand)
    {
        return false;
    }

    // Evaluate all remaining operators.
    while (!ops.empty())
    {

        // Unmatched opening parenthesis.
        if (ops.top() == '(')
        {
            return false;
        }

        if (!evaluateTop(values, ops))
        {
            return false;
        }
    }

    // Exactly one final result must remain.
    if (values.size() != 1)
    {
        return false;
    }

    answer = values.top();

    return true;
}

// ------------------------------------------------------------
// STEP 6: Driver code
// ------------------------------------------------------------

int main()
{

    string expression = "(2 + 3) * 4";

    long long answer;

    if (evaluateInfix(expression, answer))
    {

        cout << "Infix Expression: "
             << expression << endl;

        cout << "Evaluated Result: "
             << answer << endl;
    }

    else
    {

        cout << "Invalid Infix Expression!" << endl;
    }

    return 0;
}

/*
    EXPECTED OUTPUT:

    Infix Expression: (2 + 3) * 4
    Evaluated Result: 20


    TIME COMPLEXITY:
        O(N)

        Every character is scanned a constant number of times.
        Every operator is pushed once and popped once.

    SPACE COMPLEXITY:
        O(N)

        Both stacks can hold O(N) elements in the worst case.
*/
