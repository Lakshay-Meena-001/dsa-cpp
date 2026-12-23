
#include <bits/stdc++.h>
using namespace std;

/*
    ============================================================
                    PREFIX EXPRESSION EVALUATION
    ============================================================

    PREFIX:
        Operator comes BEFORE its operands.

        Example:
            Infix  : 2 + (3 * 4)
            Prefix : + 2 * 3 4

    CORE IDEA:
        1. Scan expression from RIGHT TO LEFT.
        2. If token is an operand, push it.
        3. If token is an operator:
             First pop  = LEFT operand
             Second pop = RIGHT operand
        4. Calculate: left operator right.
        5. Push the result.

    IMPORTANT:
        Prefix evaluation ka pop order Postfix se different hai.

        Prefix:
            First pop  -> LEFT
            Second pop -> RIGHT

        Postfix:
            First pop  -> RIGHT
            Second pop -> LEFT

    LIMITATIONS OF THIS VERSION:
        - Supports non-negative integer operands.
        - Tokens must be separated by spaces.
        - Supports +, -, *, /, %.
        - No unary operators or negative literal operands yet.
        - No floating-point arithmetic.
        - Does not check long long overflow.
        - Division follows C++ integer division rules.
*/

// ------------------------------------------------------------
// STEP 1: Check whether a token is a valid non-negative integer
// ------------------------------------------------------------

bool isNumber(const string &token)
{

    if (token.empty())
    {
        return false;
    }

    for (char ch : token)
    {

        if (!isdigit(static_cast<unsigned char>(ch)))
        {
            return false;
        }
    }

    return true;
}

// ------------------------------------------------------------
// STEP 2: Check whether a token is a supported operator
// ------------------------------------------------------------

bool isOperator(const string &token)
{

    return token == "+" ||
           token == "-" ||
           token == "*" ||
           token == "/" ||
           token == "%";
}

// ------------------------------------------------------------
// STEP 3: Perform the arithmetic operation
// ------------------------------------------------------------

bool applyOperation(long long left, long long right, const string &op, long long &result)
{

    if (op == "+")
    {
        result = left + right;
    }

    else if (op == "-")
    {
        result = left - right;
    }

    else if (op == "*")
    {
        result = left * right;
    }

    else if (op == "/")
    {

        // Division by zero is invalid.
        if (right == 0)
        {
            return false;
        }

        result = left / right;
    }

    else if (op == "%")
    {

        // Modulo by zero is invalid.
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
// STEP 4: Evaluate the Prefix expression
// ------------------------------------------------------------

bool evaluatePrefix(const string &expression, long long &answer)
{

    // Stack stores operands and intermediate results.
    stack<long long> st;

    // Tokenize the input.
    istringstream iss(expression);

    vector<string> tokens;
    string token;

    while (iss >> token)
    {
        tokens.push_back(token);
    }

    // Empty expression is invalid.
    if (tokens.empty())
    {
        return false;
    }

    /*
        PREFIX EVALUATION:
        Scan from RIGHT TO LEFT.

        Example:
            + 2 * 3 4

        Scan order:
            4 -> 3 -> * -> 2 -> +
    */

    for (int i = static_cast<int>(tokens.size()) - 1; i >= 0; i--)
    {

        token = tokens[i];

        // CASE 1: Operand
        if (isNumber(token))
        {

            st.push(stoll(token));
        }

        // CASE 2: Operator
        else if (isOperator(token))
        {

            // Operator requires two operands.
            if (st.size() < 2)
            {
                return false;
            }

            /*
                IMPORTANT POP ORDER:

                First pop  = LEFT operand
                Second pop = RIGHT operand

                This is specific to Prefix evaluation.
            */

            long long left = st.top();
            st.pop();

            long long right = st.top();
            st.pop();

            long long result;

            // Perform the operation.
            if (!applyOperation(left, right, token, result))
            {
                return false;
            }

            // Push intermediate result.
            st.push(result);
        }

        // CASE 3: Invalid token
        else
        {

            return false;
        }
    }

    /*
        A valid expression must leave exactly
        ONE final result in the stack.
    */

    if (st.size() != 1)
    {
        return false;
    }

    answer = st.top();

    return true;
}

// ------------------------------------------------------------
// STEP 5: Driver code
// ------------------------------------------------------------

int main()
{

    string prefix = "+ 2 * 3 4";

    long long answer;

    if (evaluatePrefix(prefix, answer))
    {

        cout << "Prefix Expression: " << prefix << endl;
        cout << "Evaluated Result: " << answer << endl;
    }

    else
    {

        cout << "Invalid Prefix Expression!" << endl;
    }

    return 0;
}

/*
    EXPECTED OUTPUT:

    Prefix Expression: + 2 * 3 4
    Evaluated Result: 14

    TIME COMPLEXITY:
        O(N), where N = number of tokens.
        Each token is processed once.

    SPACE COMPLEXITY:
        O(N), for the token vector and stack.

    For a more precise input-size analysis:
        Tokenization takes O(L), where L is input length.
        Evaluation takes O(N).
*/
