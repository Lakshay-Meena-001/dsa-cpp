
/*
Question:
Convert a Postfix expression into a Prefix expression
using a Stack.

Input:
Postfix = "AB+C*"

Output:
Prefix = "*+ABC"


--------------------------------------------------
CORE CONCEPT
--------------------------------------------------

Postfix:
Operator comes after operands.

Example:
AB+

Prefix:
Operator comes before operands.

Example:
+AB


Example:
Postfix = AB+C*

Grouping:
(A+B)*C

Prefix:
*+ABC


--------------------------------------------------
APPROACH
--------------------------------------------------

1. Create an empty stack<string>.
2. Traverse Postfix from Left to Right.
3. If an operand is found:
      Convert it into a string and push it.
4. If an operator is found:
      Check whether at least two expressions exist.
5. Pop the first expression.
      It is the RIGHT operand.
6. Pop the second expression.
      It is the LEFT operand.
7. Build:
      operator + left + right
8. Push the combined expression.
9. After traversal, exactly one expression
   must remain.
10. Return that expression.


--------------------------------------------------
IMPORTANT RULES
--------------------------------------------------

1. Traversal:
   Left to Right.

2. Operand:
   Push into stack.

3. Operator:
   Pop two expressions.

4. First Pop:
   RIGHT operand.

5. Second Pop:
   LEFT operand.

6. Combination:
   operator + left + right

7. Valid Expression:
   Exactly one expression must remain
   after processing all tokens.


--------------------------------------------------
CODE
--------------------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;


// --------------------------------------------------
// FUNCTION 1: isOperator()
// --------------------------------------------------

// Checks whether a character is a supported
// binary arithmetic operator.

bool isOperator(char ch)
{
    return ch == '+' ||
           ch == '-' ||
           ch == '*' ||
           ch == '/' ||
           ch == '^' ||
           ch == '%';
}


// --------------------------------------------------
// FUNCTION 2: postfixToPrefix()
// --------------------------------------------------

// Converts Postfix into Prefix.
//
// Data Structure:
// stack<string>
//
// Stack stores:
// Operands and complete sub-expressions.
//
// Traversal:
// Left to Right.

string postfixToPrefix(string postfix)
{
    stack<string> st;

    // Traverse the Postfix expression.
    for (char ch : postfix)
    {
        // Ignore spaces.
        if (ch == ' ')
        {
            continue;
        }


        // ------------------------------------------
        // CASE 1: Operand
        // ------------------------------------------

        if (isalnum(static_cast<unsigned char>(ch)))
        {
            // Convert character into a string.
            string operand(1, ch);

            // Push operand into stack.
            st.push(operand);
        }


        // ------------------------------------------
        // CASE 2: Operator
        // ------------------------------------------

        else if (isOperator(ch))
        {
            // Binary operator requires two expressions.

            if (st.size() < 2)
            {
                return "Invalid Expression";
            }


            // First pop = RIGHT operand.

            string right = st.top();

            st.pop();


            // Second pop = LEFT operand.

            string left = st.top();

            st.pop();


            // Construct Prefix expression.
            //
            // Prefix format:
            // Operator + Left + Right

            string combined =
                string(1, ch) + left + right;


            // Push the combined expression.

            st.push(combined);
        }


        // ------------------------------------------
        // CASE 3: Invalid Character
        // ------------------------------------------

        else
        {
            return "Invalid Expression";
        }
    }


    // ----------------------------------------------
    // FINAL VALIDATION
    // ----------------------------------------------

    // Exactly one complete expression must remain.

    if (st.size() != 1)
    {
        return "Invalid Expression";
    }

    return st.top();
}


// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

int main()
{
    string postfix = "AB+C*";

    string prefix = postfixToPrefix(postfix);

    cout << "Postfix : " << postfix << endl;

    cout << "Prefix  : " << prefix << endl;

    return 0;
}


/*
--------------------------------------------------
PATTERN USED
--------------------------------------------------

Stack-Based Expression Reconstruction

Traversal:
Left to Right

Data Structure:
Stack<string>

Stack stores:
Operands and complete sub-expressions.

Important:
We are converting expression notation.
We are NOT calculating the numerical result.


--------------------------------------------------
DETAILED DRY RUN
--------------------------------------------------

Input:
A B + C *


INITIAL STATE:

Stack = Empty


STEP 1:
Token = A

A is an operand.

Action:
Push A.

Stack:
A


STEP 2:
Token = B

B is an operand.

Action:
Push B.

Stack:
A, B


STEP 3:
Token = +

+ is an operator.

Two expressions are available.

First Pop:
B

B is the RIGHT operand.

Second Pop:
A

A is the LEFT operand.

Build Prefix:

+AB

Push the combined expression.

Stack:
+AB


STEP 4:
Token = C

C is an operand.

Action:
Push C.

Stack:
+AB, C


STEP 5:
Token = *

* is an operator.

Two expressions are available.

First Pop:
C

C is the RIGHT operand.

Second Pop:
+AB

+AB is the LEFT operand.

Build Prefix:

*+ABC

Push the combined expression.

Stack:
*+ABC


STEP 6:
End of expression.

Stack size = 1

Therefore, the expression is valid.


FINAL PREFIX:

*+ABC


--------------------------------------------------
VISUAL DRY RUN
--------------------------------------------------

Token     Operation              Stack
----------------------------------------------
A         Push A                 A
B         Push B                 A, B
+         Combine A,B            +AB
C         Push C                 +AB, C
*         Combine +AB,C          *+ABC


--------------------------------------------------
ANOTHER DRY RUN: SUBTRACTION
--------------------------------------------------

Postfix:
AB-

STEP 1:
A -> Push

Stack:
A

STEP 2:
B -> Push

Stack:
A, B

STEP 3:
- -> Operator

First pop:
B = RIGHT operand

Second pop:
A = LEFT operand

Build Prefix:
-AB

Final Stack:
-AB

Final Prefix:
-AB


IMPORTANT:
The operand order must be preserved.

A-B is not the same as B-A.


--------------------------------------------------
TIME COMPLEXITY
--------------------------------------------------

Let N = number of tokens.

1. Every token is visited once.
   O(N)

2. Every operand is pushed once.
   O(N) total

3. Every operator:
   - Pops two expressions.
   - Pushes one combined expression.

Total stack operations = O(N).

Therefore:

Time Complexity = O(N)


Important Implementation Detail:

This implementation uses string concatenation.

Repeatedly copying previously constructed
sub-expressions can add character-copying overhead.

The O(N) analysis describes token and stack
operations.

An expression tree or efficient output-building
representation is preferable for strict linear
construction.


--------------------------------------------------
AUXILIARY SPACE COMPLEXITY
--------------------------------------------------

Stack:
Worst-case stack size = O(N).

Final Prefix expression:
O(N) characters.

Therefore:

Auxiliary Space Complexity = O(N)

This excludes the input string.


--------------------------------------------------
IMPORTANT OBSERVATIONS
--------------------------------------------------

1. Postfix is scanned Left to Right.

2. Operands are pushed directly into stack.

3. Operators consume two expressions.

4. First popped expression is RIGHT operand.

5. Second popped expression is LEFT operand.

6. Prefix format places the operator first.

7. No precedence calculation is required.

8. Original expression grouping is preserved.

9. No numerical evaluation is performed.

10. Exactly one expression must remain at the end.


--------------------------------------------------
COMMON MISTAKES
--------------------------------------------------

1. Scanning Postfix from Right to Left.

2. Reversing the operand order.

3. Building left + operator + right
   instead of operator + left + right.

4. Forgetting to push the combined expression.

5. Accepting multiple expressions at the end.

6. Confusing conversion with evaluation.


--------------------------------------------------
INVALID EXPRESSION EXAMPLES
--------------------------------------------------

Postfix = A+

Invalid:
Only one operand is available for the operator.

Postfix = AB

Invalid:
Two expressions remain.

Postfix = AB+

Valid:
One complete expression remains.

Postfix = ABC+

Invalid:
Two expressions remain after processing.


--------------------------------------------------
LIMITATIONS
--------------------------------------------------

This implementation supports:
- Single-character operands.
- Binary arithmetic operators.
- Basic invalid-expression checks.

It does not fully support:
- Multi-digit numbers as separate tokens.
- Decimal numbers.
- Unary operators.
- Strict mathematical grammar validation.

For advanced parsing, tokenization is required.


--------------------------------------------------
INTERVIEW EXPLANATION
--------------------------------------------------

"I use a stack of strings.

I traverse the Postfix expression from
left to right.

Whenever I encounter an operand, I push it.

Whenever I encounter an operator, I pop
the right operand first and then the left operand.

I construct a Prefix expression by placing
the operator before the left and right operands.

I push the combined expression back.

At the end, exactly one expression must remain.

The number of stack operations is linear
in the number of tokens. String copying can
add overhead in this implementation."
--------------------------------------------------
*/
