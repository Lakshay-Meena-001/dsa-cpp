
/*
Question:
Evaluate a valid Postfix expression using a Stack.

Input:
Postfix = "2 3 4 * +"

Output:
14


--------------------------------------------------
CORE CONCEPT
--------------------------------------------------

Postfix:
Operator comes after its operands.

Example:
2 3 +

Meaning:
2 + 3

Answer:
5

In Postfix evaluation, we use a stack of numbers.

Operand:
Push into stack.

Operator:
Pop two numbers, perform the operation,
and push the result back.


--------------------------------------------------
APPROACH
--------------------------------------------------

1. Create an empty stack<long long>.
2. Read the expression token by token.
3. If a numeric operand is found:
      Convert it into a number.
      Push it into the stack.
4. If an operator is found:
      Check whether two operands are available.
5. First pop:
      Right operand.
6. Second pop:
      Left operand.
7. Calculate:
      left operator right
8. Push the result back into the stack.
9. After processing all tokens:
      Exactly one value must remain.
10. Return the final value.


--------------------------------------------------
IMPORTANT RULES
--------------------------------------------------

1. Postfix traversal:
   Left to Right.

2. Operand:
   Push into stack.

3. Operator:
   Pop two numbers.

4. First pop:
   Right operand.

5. Second pop:
   Left operand.

6. Operation:
   left operator right

7. Division:
   Check division by zero.

8. Final validation:
   Exactly one number must remain.


--------------------------------------------------
CODE
--------------------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

// --------------------------------------------------
// FUNCTION 1: isNumber()
// --------------------------------------------------

// Checks whether a token contains a non-negative
// integer.
//
// Examples:
// "123" -> true
// "45"  -> true
// "+"   -> false
// "12A" -> false
//
// This basic implementation uses non-negative
// integer operands.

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

// --------------------------------------------------
// FUNCTION 2: isOperator()
// --------------------------------------------------

bool isOperator(const string &token)
{
    return token == "+" ||
           token == "-" ||
           token == "*" ||
           token == "/" ||
           token == "%";
}

// --------------------------------------------------
// FUNCTION 3: applyOperation()
// --------------------------------------------------

// Performs the requested arithmetic operation.
//
// left  = second popped value
// right = first popped value
//
// Returns false if an operation is invalid.

bool applyOperation(
    long long left,
    long long right,
    const string &op,
    long long &result)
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
        // Division by zero is not allowed.
        if (right == 0)
        {
            return false;
        }

        // Integer division truncates toward zero.
        result = left / right;
    }
    else if (op == "%")
    {
        // Modulo by zero is not allowed.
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

// --------------------------------------------------
// FUNCTION 4: evaluatePostfix()
// --------------------------------------------------

// Evaluates a Postfix expression.
//
// Data Structure:
// stack<long long>
//
// Traversal:
// Left to Right.
//
// Returns true if evaluation is successful.
// Stores the answer in the result variable.

bool evaluatePostfix(
    const string &postfix,
    long long &result)
{
    stack<long long> st;

    // Read whitespace-separated tokens.
    istringstream iss(postfix);

    string token;

    // Process every token.
    while (iss >> token)
    {
        // ------------------------------------------
        // CASE 1: Operand
        // ------------------------------------------

        if (isNumber(token))
        {
            long long value = stoll(token);

            st.push(value);
        }

        // ------------------------------------------
        // CASE 2: Operator
        // ------------------------------------------

        else if (isOperator(token))
        {
            // A binary operator needs two operands.

            if (st.size() < 2)
            {
                return false;
            }

            // First pop = RIGHT operand.

            long long right = st.top();

            st.pop();

            // Second pop = LEFT operand.

            long long left = st.top();

            st.pop();

            // Calculate the operation.

            long long calculatedResult;

            bool valid = applyOperation(
                left,
                right,
                token,
                calculatedResult);

            if (!valid)
            {
                return false;
            }

            // Push calculated result back.

            st.push(calculatedResult);
        }

        // ------------------------------------------
        // CASE 3: Invalid Token
        // ------------------------------------------

        else
        {
            return false;
        }
    }

    // ----------------------------------------------
    // FINAL VALIDATION
    // ----------------------------------------------

    // A valid Postfix expression must leave
    // exactly one value in the stack.

    if (st.size() != 1)
    {
        return false;
    }

    result = st.top();

    return true;
}

// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

int main()
{
    string postfix = "2 3 4 * +";

    long long answer;

    if (evaluatePostfix(postfix, answer))
    {
        cout << "Postfix : " << postfix << endl;

        cout << "Answer  : " << answer << endl;
    }
    else
    {
        cout << "Invalid Postfix Expression" << endl;
    }

    return 0;
}

/*
--------------------------------------------------
PATTERN USED
--------------------------------------------------

Stack-Based Expression Evaluation

Traversal:
Left to Right

Data Structure:
Stack<long long>

Stack stores:
Numerical operands and intermediate results.

Pattern:

Operand -> Push

Operator ->
    Pop Right
    Pop Left
    Calculate
    Push Result


--------------------------------------------------
DETAILED DRY RUN
--------------------------------------------------

Input:
2 3 4 * +

Initial Stack:
Empty


STEP 1:
Token = 2

2 is an operand.

Push 2.

Stack:
2


STEP 2:
Token = 3

3 is an operand.

Push 3.

Stack:
2, 3


STEP 3:
Token = 4

4 is an operand.

Push 4.

Stack:
2, 3, 4


STEP 4:
Token = *

* is an operator.

First pop:
Right = 4

Second pop:
Left = 3

Operation:
3 * 4 = 12

Push 12.

Stack:
2, 12


STEP 5:
Token = +

+ is an operator.

First pop:
Right = 12

Second pop:
Left = 2

Operation:
2 + 12 = 14

Push 14.

Stack:
14


STEP 6:
End of expression.

Stack size = 1.

Final Answer:
14


--------------------------------------------------
VISUAL DRY RUN
--------------------------------------------------

Token     Operation         Stack
--------------------------------------
2         Push 2            2
3         Push 3            2, 3
4         Push 4            2, 3, 4
*         3 * 4 = 12        2, 12
+         2 + 12 = 14       14


--------------------------------------------------
ANOTHER DRY RUN: SUBTRACTION
--------------------------------------------------

Postfix:
8 3 -

STEP 1:
Push 8.

Stack:
8

STEP 2:
Push 3.

Stack:
8, 3

STEP 3:
Operator = -

First pop:
Right = 3

Second pop:
Left = 8

Operation:
8 - 3 = 5

Push 5.

Final Stack:
5

Final Answer:
5


IMPORTANT:
Do not calculate 3 - 8.

The first popped value is always
the RIGHT operand for Postfix evaluation.


--------------------------------------------------
TIME COMPLEXITY
--------------------------------------------------

Let N = number of tokens.

1. Every token is processed once.
   O(N)

2. Every operand is pushed once.
   O(N) total

3. Every operator:
   - Pops two values.
   - Pushes one result.

Total stack operations = O(N).

Therefore:

Time Complexity = O(N) in number of tokens,
assuming bounded-size integer arithmetic.

More precisely, token parsing also takes time
proportional to the total input length.


--------------------------------------------------
AUXILIARY SPACE COMPLEXITY
--------------------------------------------------

In the worst case, all tokens can be operands
before an operator is encountered.

Therefore, stack size can reach O(N).

Auxiliary Space Complexity = O(N)


--------------------------------------------------
IMPORTANT OBSERVATIONS
--------------------------------------------------

1. Postfix is scanned Left to Right.

2. Operands are pushed into stack.

3. Operators trigger arithmetic operations.

4. First popped value is RIGHT operand.

5. Second popped value is LEFT operand.

6. Intermediate results are pushed back.

7. No operator precedence calculation is needed.

8. Parentheses are not required in Postfix.

9. Exactly one value must remain at the end.

10. Division by zero must be handled.


--------------------------------------------------
COMMON MISTAKES
--------------------------------------------------

1. Reversing operand order.

2. Using int when larger values may be required.

3. Forgetting to push the calculated result.

4. Popping operands without checking stack size.

5. Ignoring division by zero.

6. Accepting multiple remaining stack values.

7. Assuming integer division produces decimals.

8. Treating negative numbers as unary operators
   without a defined tokenization strategy.


--------------------------------------------------
LIMITATIONS
--------------------------------------------------

This basic implementation supports:
- Whitespace-separated non-negative integers.
- Binary +, -, *, / and % operators.
- Basic malformed-expression checks.
- Division by zero checks.

It does not fully handle:
- Negative integer literals.
- Unary operators.
- Floating-point operands.
- Overflow detection.
- Exponentiation.

Integer division truncates toward zero.

For example:
7 / 2 = 3

For full arithmetic validation, additional
overflow and token checks are required.


--------------------------------------------------
INTERVIEW EXPLANATION
--------------------------------------------------

"I use a stack to evaluate the Postfix expression.

I traverse the expression from left to right.

If I encounter an operand, I push it.

If I encounter an operator, I pop the right
operand first and then the left operand.

I perform the operation in left-right order
and push the result back.

After processing all tokens, exactly one
value must remain in the stack.

The time complexity is O(N), and auxiliary
space complexity is O(N)."
--------------------------------------------------
*/
