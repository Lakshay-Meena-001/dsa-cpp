
#include <bits/stdc++.h>
using namespace std;

/*
    ============================================================
       INFIX EVALUATION: BINARY + UNARY MINUS
       USING TWO STACKS
    ============================================================

    SUPPORTED:
        +, -, *, /, %
        Parentheses
        Multi-digit integer operands
        Unary minus
        Chained unary minus

    EXAMPLES:
        -5 + 3       = -2
        2 * -3       = -6
        -(2 + 3)     = -5
        2--3         = 5
        --5          = 5
        -(2+3)*4     = -20

    INTERNAL REPRESENTATION:
        User's unary '-' is represented as '~'.

        '~' is NOT an input operator.
        It is an internal marker for unary minus.

    LIMITATIONS:
        - Unary plus is not supported.
        - No exponentiation.
        - No floating-point operands.
        - No implicit multiplication.
        - No overflow checking.
*/

// ------------------------------------------------------------
// STEP 1: Binary operator check
// ------------------------------------------------------------

bool isBinaryOperator(char ch)
{

    return ch == '+' ||
           ch == '-' ||
           ch == '*' ||
           ch == '/' ||
           ch == '%';
}

// ------------------------------------------------------------
// STEP 2: Precedence
// ------------------------------------------------------------

int precedence(char op)
{

    // Unary minus has higher precedence than binary operators.
    if (op == '~')
    {
        return 3;
    }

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
// STEP 3: Apply binary operation
// ------------------------------------------------------------

bool applyBinary(long long left, long long right, char op, long long &result)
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
// STEP 4: Apply unary minus
// ------------------------------------------------------------

bool evaluateUnary(stack<long long> &values)
{

    // Unary operator requires exactly one available operand.
    if (values.empty())
    {
        return false;
    }

    long long operand = values.top();
    values.pop();

    // Negate the operand.
    long long result = -operand;

    values.push(result);

    return true;
}

// ------------------------------------------------------------
// STEP 5: Evaluate top operator
// ------------------------------------------------------------

bool evaluateTop(
    stack<long long> &values,
    stack<char> &ops)
{

    if (ops.empty())
    {
        return false;
    }

    char op = ops.top();
    ops.pop();

    // Unary minus: only one operand required.
    if (op == '~')
    {

        return evaluateUnary(values);
    }

    // Binary operators require two operands.
    if (values.size() < 2)
    {
        return false;
    }

    // First pop = right operand.
    long long right = values.top();
    values.pop();

    // Second pop = left operand.
    long long left = values.top();
    values.pop();

    long long result;

    if (!applyBinary(left, right, op, result))
    {
        return false;
    }

    values.push(result);

    return true;
}

// ------------------------------------------------------------
// STEP 6: Main evaluation function
// ------------------------------------------------------------

bool evaluateInfix(const string &expression, long long &answer)
{

    stack<long long> values;
    stack<char> ops;

    bool expectOperand = true;

    int n = expression.size();

    if (n == 0)
    {
        return false;
    }

    for (int i = 0; i < n; i++)
    {

        char ch = expression[i];

        // Ignore whitespace.
        if (isspace(static_cast<unsigned char>(ch)))
        {
            continue;
        }

        // CASE 1: Number
        if (isdigit(static_cast<unsigned char>(ch)))
        {

            if (!expectOperand)
            {
                return false;
            }

            long long number = 0;

            // Read the complete multi-digit number.
            while (
                i < n &&
                isdigit(static_cast<unsigned char>(expression[i])))
            {

                number = number * 10 + (expression[i] - '0');

                i++;
            }

            i--;

            values.push(number);

            expectOperand = false;
        }

        // CASE 2: Opening parenthesis
        else if (ch == '(')
        {

            if (!expectOperand)
            {
                return false;
            }

            ops.push('(');

            expectOperand = true;
        }

        // CASE 3: Closing parenthesis
        else if (ch == ')')
        {

            if (expectOperand)
            {
                return false;
            }

            // Evaluate until matching opening parenthesis.
            while (!ops.empty() && ops.top() != '(')
            {

                if (!evaluateTop(values, ops))
                {
                    return false;
                }
            }

            if (ops.empty())
            {
                return false;
            }

            // Remove '('.
            ops.pop();

            /*
                IMPORTANT:

                Example:
                    -(2 + 3)

                After evaluating 2 + 3:
                    values = [5]
                    ops    = [~]

                We must apply unary minus immediately
                after closing the parenthesis.
            */

            while (!ops.empty() && ops.top() == '~')
            {

                if (!evaluateTop(values, ops))
                {
                    return false;
                }
            }

            expectOperand = false;
        }

        // CASE 4: Operator
        else if (isBinaryOperator(ch))
        {

            /*
                If an operand is expected, '-' is unary.

                Examples:
                    -5
                    2 * -3
                    -(2 + 3)
                    2--3
            */

            if (expectOperand)
            {

                if (ch == '-')
                {

                    // Internal marker for unary minus.
                    ops.push('~');

                    // Still expecting an operand.
                    expectOperand = true;
                }

                else
                {

                    // +, *, /, % cannot be unary in this version.
                    return false;
                }
            }

            else
            {

                /*
                    This is a binary operator.

                    Process operators with greater OR equal
                    precedence before pushing current operator.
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

                ops.push(ch);

                expectOperand = true;
            }
        }

        // CASE 5: Invalid character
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

        if (ops.top() == '(')
        {
            return false;
        }

        if (!evaluateTop(values, ops))
        {
            return false;
        }
    }

    // Exactly one result must remain.
    if (values.size() != 1)
    {
        return false;
    }

    answer = values.top();

    return true;
}

// ------------------------------------------------------------
// STEP 7: Driver code
// ------------------------------------------------------------

int main()
{

    vector<string> expressions = {
        "-5 + 3",
        "2 * -3",
        "-(2 + 3)",
        "2--3",
        "--5",
        "-(2+3)*4"};

    for (const string &expression : expressions)
    {

        long long answer;

        cout << expression << " = ";

        if (evaluateInfix(expression, answer))
        {
            cout << answer << endl;
        }

        else
        {
            cout << "Invalid Expression" << endl;
        }
    }

    return 0;
}

/*
    EXPECTED OUTPUT:

    -5 + 3 = -2
    2 * -3 = -6
    -(2 + 3) = -5
    2--3 = 5
    --5 = 5
    -(2+3)*4 = -20


    TIME COMPLEXITY:
        O(N)

    SPACE COMPLEXITY:
        O(N)

    N = number of characters in the expression.

    Every operator is pushed and popped at most once.
*/
