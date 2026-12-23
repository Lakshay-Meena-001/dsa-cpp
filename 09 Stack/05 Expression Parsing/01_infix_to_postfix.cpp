
/*
Question:
Convert an Infix expression into a Postfix expression
using a Stack.

Input:
Infix = "A+B*C"

Output:
Postfix = "ABC*+"

Core Concept:
Infix:
The operator is written between operands.
Example: A + B

Postfix:
The operator is written after its operands.
Example: AB+

In Postfix, parentheses are not required because
the order of operations is already determined
by the position of operators.


Approach:
1. Create an empty stack to store operators.
2. Create an empty string to store the result.
3. Traverse the Infix expression from left to right.
4. If an operand is found:
      Add it directly to the result.
5. If '(' is found:
      Push it into the stack.
6. If ')' is found:
      Pop operators into the result until '(' is found.
      Remove '(' from the stack.
7. If an operator is found:
      Pop operators having higher precedence.
      Also pop equal-precedence operators when
      the current operator is left-associative.
      Push the current operator.
8. After traversal:
      Pop all remaining operators into the result.
9. Return the Postfix expression.


Important Rules:

1. Operand:
   Directly goes into the output.

2. Opening Parenthesis '(':
   Push into the stack.

3. Closing Parenthesis ')':
   Pop until the matching '(' is found.
   Do not add parentheses to the output.

4. Higher Precedence:
   Higher-precedence operators are processed first.

5. Equal Precedence:
   For left-associative operators (+, -, *, /, %),
   pop the existing operator first.

6. Right Associativity:
   For mathematical exponentiation (^),
   do not pop an equal-precedence operator.

7. Parentheses:
   An opening parenthesis acts as a boundary.
*/


#include <bits/stdc++.h>
using namespace std;


// --------------------------------------------------
// FUNCTION 1: precedence()
// --------------------------------------------------

// Returns the precedence of an operator.
//
// Higher value means higher precedence.
//
// ^       -> 3
// *, /, % -> 2
// +, -    -> 1

int precedence(char op)
{
    if (op == '^')
        return 3;

    if (op == '*' || op == '/' || op == '%')
        return 2;

    if (op == '+' || op == '-')
        return 1;

    return -1;
}


// --------------------------------------------------
// FUNCTION 2: isRightAssociative()
// --------------------------------------------------

// Mathematical exponentiation is right-associative.
//
// A ^ B ^ C means:
// A ^ (B ^ C)
//
// Therefore, equal-precedence ^ operators
// should not be popped in normal Infix to Postfix.

bool isRightAssociative(char op)
{
    return op == '^';
}


// --------------------------------------------------
// FUNCTION 3: infixToPostfix()
// --------------------------------------------------

// Converts an Infix expression into Postfix.
//
// Data Structures Used:
// 1. Stack<char> -> Stores operators and '('.
// 2. String ans  -> Stores the final Postfix expression.
//
// Traversal:
// Left to Right.

string infixToPostfix(string infix)
{
    stack<char> st;

    string ans = "";

    // Traverse every character of the expression.
    for (char ch : infix)
    {
        // Ignore spaces.
        if (ch == ' ')
        {
            continue;
        }


        // ------------------------------------------
        // CASE 1: Operand
        // ------------------------------------------

        // Operand can be an alphabet or digit.
        // Example: A, B, X, 1, 2, etc.

        if (isalnum(static_cast<unsigned char>(ch)))
        {
            // Operands directly go into the output.
            ans += ch;
        }


        // ------------------------------------------
        // CASE 2: Opening Parenthesis
        // ------------------------------------------

        else if (ch == '(')
        {
            // Push '(' into the stack.
            st.push(ch);
        }


        // ------------------------------------------
        // CASE 3: Closing Parenthesis
        // ------------------------------------------

        else if (ch == ')')
        {
            // Pop operators until '(' is found.

            while (!st.empty() && st.top() != '(')
            {
                ans += st.top();

                st.pop();
            }

            // Remove the matching '('.
            // Parentheses are not included in Postfix.

            if (!st.empty())
            {
                st.pop();
            }
        }


        // ------------------------------------------
        // CASE 4: Operator
        // ------------------------------------------

        else
        {
            // Pop operators according to:
            //
            // 1. Higher precedence.
            // 2. Equal precedence when current operator
            //    is left-associative.
            //
            // '(' is a boundary and must never be
            // compared as an operator.

            while (
                !st.empty() &&
                st.top() != '(' &&
                (
                    precedence(st.top()) > precedence(ch) ||

                    (
                        precedence(st.top()) == precedence(ch) &&
                        !isRightAssociative(ch)
                    )
                )
            )
            {
                // Move the previous operator to output.
                ans += st.top();

                st.pop();
            }

            // Push the current operator.
            st.push(ch);
        }
    }


    // ----------------------------------------------
    // STEP 5: Process Remaining Operators
    // ----------------------------------------------

    // After the entire expression is scanned,
    // all remaining operators must be added
    // to the Postfix output.

    while (!st.empty())
    {
        // A valid expression should not leave '(' here.
        // This teaching implementation assumes valid input.

        ans += st.top();

        st.pop();
    }

    return ans;
}


// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

int main()
{
    string infix = "A+B*C";

    string postfix = infixToPostfix(infix);

    cout << "Infix   : " << infix << endl;

    cout << "Postfix : " << postfix << endl;

    return 0;
}


/*
------------------------------------------------------
PATTERN USED
------------------------------------------------------

Stack-Based Expression Conversion

Traversal:
Left to Right

Stack:
Stores operators and opening parentheses.

Output:
Stores operands and processed operators.

Each operator:
- Is pushed at most once.
- Is popped at most once.


------------------------------------------------------
DETAILED DRY RUN
------------------------------------------------------

Input:
A + B * C

Initial State:

Stack  = Empty
Output = Empty


STEP 1:
Token = A

A is an operand.

Action:
Add A directly to output.

Stack  = Empty
Output = A


STEP 2:
Token = +

+ is an operator.

Stack is empty.

Action:
Push + into stack.

Stack  = +
Output = A


STEP 3:
Token = B

B is an operand.

Action:
Add B directly to output.

Stack  = +
Output = AB


STEP 4:
Token = *

* is an operator.

Check the top of stack:

Top = +
Current = *

Precedence(+)=1
Precedence(*)=2

Since current operator has higher precedence,
do not pop +.

Action:
Push * into stack.

Stack  = +, *
Output = AB


STEP 5:
Token = C

C is an operand.

Action:
Add C directly to output.

Stack  = +, *
Output = ABC


STEP 6:
End of expression.

No more input tokens.

Pop remaining operators.

First pop:
* 

Stack  = +
Output = ABC*

Second pop:
+

Stack  = Empty
Output = ABC*+


FINAL OUTPUT:

ABC*+


------------------------------------------------------
VISUAL DRY RUN
------------------------------------------------------

Expression: A+B*C

Token     Stack       Output
--------------------------------
A         Empty       A
+         +           A
B         +           AB
*         +, *        AB
C         +, *        ABC
End       +           ABC*
End       Empty       ABC*+


------------------------------------------------------
TIME COMPLEXITY
------------------------------------------------------

Let N = number of characters in the expression.

1. The expression is traversed once.
   Cost = O(N)

2. Every operand is added to output once.
   Cost = O(N)

3. Every operator is pushed at most once
   and popped at most once.

   Total stack operations = O(N)

Therefore:

Time Complexity = O(N)


Why not O(N^2)?

Although a while loop is present inside the for loop,
an operator cannot be popped repeatedly.

Each operator is pushed once and popped once.
Therefore, total stack operations are linear.


------------------------------------------------------
AUXILIARY SPACE COMPLEXITY
------------------------------------------------------

In the worst case, all operators may remain
inside the stack before being popped.

Example:
A+B+C+D+E

Stack may temporarily store multiple operators.

Maximum stack size = O(N)

Therefore:

Auxiliary Space Complexity = O(N)

Note:
The output string also requires O(N) space,
but it is not included in auxiliary stack space.


------------------------------------------------------
IMPORTANT OBSERVATIONS
------------------------------------------------------

1. Operands go directly into the output.

2. Operators are temporarily stored in a stack.

3. Higher-precedence operators are processed first.

4. Equal-precedence operators require
   associativity handling.

5. Left-associative operators are popped
   when precedence is equal.

6. Right-associative exponentiation is not popped
   on equal precedence.

7. Opening parenthesis acts as a stack boundary.

8. Closing parenthesis causes operators to be
   popped until the matching opening parenthesis.

9. Parentheses do not appear in the final Postfix.

10. Each operator is pushed and popped at most once.


------------------------------------------------------
COMMON MISTAKES
------------------------------------------------------

1. Adding operators directly to output without
   checking precedence.

2. Forgetting to pop operators at the end.

3. Popping '(' into the output.

4. Forgetting to remove '(' after encountering ')'.

5. Handling all equal-precedence operators
   identically without considering associativity.

6. Treating mathematical ^ as C++ exponentiation.
   In C++, ^ is bitwise XOR.

7. Reversing operand order unnecessarily.


------------------------------------------------------
LIMITATIONS OF THIS IMPLEMENTATION
------------------------------------------------------

This is a foundational teaching implementation.

It supports:
- Single-character operands.
- Binary operators.
- Parentheses.
- Operator precedence.
- Associativity.

It does not fully validate:
- Mismatched parentheses.
- Invalid characters.
- Consecutive operators.
- Unary minus.
- Multi-digit numbers.
- Decimal numbers.

For multi-digit operands, a token-based parser is needed.

For invalid input, additional validation is required.


------------------------------------------------------
INTERVIEW EXPLANATION
------------------------------------------------------

"I use a stack to temporarily store operators.

I scan the Infix expression from left to right.

Operands are directly added to the output.

For operators, I compare precedence and
associativity with the operator at the top of
the stack.

If the previous operator must be processed first,
I pop it into the output.

Parentheses control the grouping of expressions.

Finally, I pop all remaining operators.

Every token is processed linearly, so the
time complexity is O(N), and the auxiliary
stack space is O(N)."
------------------------------------------------------
*/
