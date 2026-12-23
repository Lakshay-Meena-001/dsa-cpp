
/*
Question:
Convert a Prefix expression into an Infix expression
using a Stack.

Input:
Prefix = "+A*BC"

Output:
Infix = "(A+(B*C))"


--------------------------------------------------
CORE CONCEPT
--------------------------------------------------

Prefix:
Operator comes before its operands.

Example:
+AB

Infix:
(A+B)


Example:
Prefix = +A*BC

Meaning:
A + (B*C)

Infix:
(A+(B*C))


--------------------------------------------------
APPROACH
--------------------------------------------------

1. Create an empty stack<string>.
2. Traverse Prefix from Right to Left.
3. If an operand is found:
      Convert it into a string and push it.
4. If an operator is found:
      Check whether at least two expressions exist.
5. Pop the first expression.
      It is the LEFT operand.
6. Pop the second expression.
      It is the RIGHT operand.
7. Build:
      (left operator right)
8. Push the combined expression.
9. After traversal, exactly one expression
   must remain.
10. Return that expression.


--------------------------------------------------
IMPORTANT RULES
--------------------------------------------------

1. Traversal:
   Right to Left.

2. Operand:
   Push into stack.

3. Operator:
   Pop two expressions.

4. First Pop:
   LEFT operand.

5. Second Pop:
   RIGHT operand.

6. Combination:
   (left operator right)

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
// FUNCTION 2: prefixToInfix()
// --------------------------------------------------

// Converts Prefix into Infix.
//
// Data Structure:
// stack<string>
//
// Stack stores:
// Operands and complete sub-expressions.
//
// Traversal:
// Right to Left.

string prefixToInfix(string prefix)
{
    stack<string> st;

    // Scan expression from right to left.
    for (int i = (int)prefix.size() - 1; i >= 0; i--)
    {
        char ch = prefix[i];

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
            // Convert character into string.
            string operand(1, ch);

            // Push operand.
            st.push(operand);
        }


        // ------------------------------------------
        // CASE 2: Operator
        // ------------------------------------------

        else if (isOperator(ch))
        {
            // A binary operator needs two expressions.

            if (st.size() < 2)
            {
                return "Invalid Expression";
            }


            // First pop = LEFT operand.

            string left = st.top();

            st.pop();


            // Second pop = RIGHT operand.

            string right = st.top();

            st.pop();


            // Construct Infix expression.

            string combined =
                "(" + left + ch + right + ")";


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
    string prefix = "+A*BC";

    string infix = prefixToInfix(prefix);

    cout << "Prefix : " << prefix << endl;

    cout << "Infix  : " << infix << endl;

    return 0;
}


/*
--------------------------------------------------
PATTERN USED
--------------------------------------------------

Stack-Based Expression Reconstruction

Traversal:
Right to Left

Data Structure:
Stack<string>

Stack stores:
Operands and complete sub-expressions.

Important:
We reconstruct the expression.
We do NOT calculate its numerical value.


--------------------------------------------------
DETAILED DRY RUN
--------------------------------------------------

Input:
+A*BC

Traversal:
Right to Left

Token Order:
C -> B -> * -> A -> +


INITIAL STATE:

Stack = Empty


STEP 1:
Token = C

C is an operand.

Action:
Push C.

Stack:
C


STEP 2:
Token = B

B is an operand.

Action:
Push B.

Stack:
C, B


STEP 3:
Token = *

* is an operator.

Two expressions are available.

First Pop:
B

B is the LEFT operand.

Second Pop:
C

C is the RIGHT operand.

Combine:

(B*C)

Push the combined expression.

Stack:
(B*C)


STEP 4:
Token = A

A is an operand.

Action:
Push A.

Stack:
(B*C), A


STEP 5:
Token = +

+ is an operator.

Two expressions are available.

First Pop:
A

A is the LEFT operand.

Second Pop:
(B*C)

This is the RIGHT operand.

Combine:

(A+(B*C))

Push the combined expression.

Stack:
(A+(B*C))


STEP 6:
End of expression.

Check stack size.

Stack size = 1

Therefore, the expression is valid.


FINAL INFIX:

(A+(B*C))


--------------------------------------------------
VISUAL DRY RUN
--------------------------------------------------

Token     Operation             Stack
---------------------------------------------
C         Push C                C
B         Push B                C, B
*         Combine B,C           (B*C)
A         Push A                (B*C), A
+         Combine A,(B*C)       (A+(B*C))


--------------------------------------------------
ANOTHER DRY RUN: SUBTRACTION
--------------------------------------------------

Prefix:
-AB

Traversal:
B -> A -> -

STEP 1:
B -> Push

Stack:
B

STEP 2:
A -> Push

Stack:
B, A

STEP 3:
- -> Operator

First pop:
A = LEFT operand

Second pop:
B = RIGHT operand

Combine:
(A-B)

Final Stack:
(A-B)

Final Infix:
(A-B)


IMPORTANT:
The first popped expression is LEFT,
not RIGHT.

If we reverse the operands, we get (B-A),
which is incorrect.


--------------------------------------------------
TIME COMPLEXITY
--------------------------------------------------

Let N = number of tokens.

1. Every token is visited exactly once.
   O(N)

2. Every operand is pushed once.
   O(N) total

3. Every operator pops two expressions
   and pushes one combined expression.

Total stack operations = O(N).

Therefore:

Time Complexity = O(N)


Important Implementation Detail:

The code uses string concatenation.

Repeatedly copying large sub-expressions can
add extra character-copying overhead.

The O(N) analysis describes token and stack
operations, not necessarily all string copies.

An expression tree or efficient output-building
approach is preferable for strict linear construction.


--------------------------------------------------
AUXILIARY SPACE COMPLEXITY
--------------------------------------------------

Stack:
Worst-case stack size = O(N).

Final reconstructed expression:
O(N) characters.

Therefore:

Auxiliary Space Complexity = O(N)

This excludes the input string.


--------------------------------------------------
IMPORTANT OBSERVATIONS
--------------------------------------------------

1. Prefix is scanned Right to Left.

2. Operands are pushed directly into stack.

3. Operators consume two expressions.

4. First popped expression is LEFT operand.

5. Second popped expression is RIGHT operand.

6. Every operator creates a larger expression.

7. Parentheses preserve the original grouping.

8. No precedence calculation is required.

9. No numerical evaluation is performed.

10. Exactly one expression must remain at the end.


--------------------------------------------------
COMMON MISTAKES
--------------------------------------------------

1. Scanning Prefix from Left to Right.

2. Using stack<char> instead of stack<string>.

3. Reversing the operand order.

4. Forgetting to push the combined expression.

5. Accepting multiple expressions remaining.

6. Confusing expression conversion with evaluation.

7. Assuming ^ is exponentiation in C++.
   It is bitwise XOR.


--------------------------------------------------
INVALID EXPRESSION EXAMPLES
--------------------------------------------------

Prefix = +A

Invalid:
Only one operand is available.

Prefix = AB

Invalid:
Two separate expressions remain.

Prefix = +AB

Valid:
One complete expression remains.

Prefix = +A*BC

Valid:
One complete expression remains.


--------------------------------------------------
LIMITATIONS
--------------------------------------------------

This implementation supports:
- Single-character operands.
- Binary arithmetic operators.
- Basic invalid-expression checks.
- Parentheses in reconstructed output.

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

I traverse the Prefix expression from
right to left.

Whenever I encounter an operand, I push it.

Whenever I encounter an operator, I pop
the left operand first and then the right operand.

I combine both into a parenthesized Infix
sub-expression and push it back.

At the end, exactly one expression must remain.

The number of stack operations is linear
in the number of tokens. String copying can
add overhead in this implementation."
--------------------------------------------------
*/
