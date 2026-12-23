
/*
Question:
Convert a Prefix expression into a Postfix expression
using a Stack.

Input:
Prefix = "*+ABC"

Output:
Postfix = "AB+C*"


--------------------------------------------------
CORE CONCEPT
--------------------------------------------------

Prefix:
Operator comes before its operands.

Example:
+AB

Postfix:
Operator comes after its operands.

Example:
AB+


Example:

Prefix:
*+ABC

Grouping:
(A+B)*C

Postfix:
AB+C*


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
      left + right + operator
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
   left + right + operator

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
// FUNCTION 2: prefixToPostfix()
// --------------------------------------------------

// Converts Prefix into Postfix.
//
// Data Structure:
// stack<string>
//
// Stack stores:
// Operands and complete sub-expressions.
//
// Traversal:
// Right to Left.

string prefixToPostfix(string prefix)
{
    stack<string> st;

    // Traverse the Prefix expression
    // from right to left.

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


            // First pop = LEFT operand.

            string left = st.top();

            st.pop();


            // Second pop = RIGHT operand.

            string right = st.top();

            st.pop();


            // Construct Postfix expression.
            //
            // Postfix format:
            // Left + Right + Operator

            string combined =
                left + right + ch;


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
    string prefix = "*+ABC";

    string postfix = prefixToPostfix(prefix);

    cout << "Prefix  : " << prefix << endl;

    cout << "Postfix : " << postfix << endl;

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
We are converting expression notation.
We are NOT calculating its numerical value.


--------------------------------------------------
DETAILED DRY RUN
--------------------------------------------------

Input:
* + A B C

Traversal:
C -> B -> A -> + -> *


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
Token = A

A is an operand.

Action:
Push A.

Stack:
C, B, A


STEP 4:
Token = +

+ is an operator.

Two expressions are available.

First Pop:
A

A is the LEFT operand.

Second Pop:
B

B is the RIGHT operand.

Build Postfix:

AB+

Push the combined expression.

Stack:
C, AB+


STEP 5:
Token = *

* is an operator.

Two expressions are available.

First Pop:
AB+

AB+ is the LEFT operand.

Second Pop:
C

C is the RIGHT operand.

Build Postfix:

AB+C*

Push the combined expression.

Stack:
AB+C*


STEP 6:
End of expression.

Stack size = 1

Therefore, the expression is valid.


FINAL POSTFIX:

AB+C*


--------------------------------------------------
VISUAL DRY RUN
--------------------------------------------------

Token     Operation              Stack
----------------------------------------------
C         Push C                 C
B         Push B                 C, B
A         Push A                 C, B, A
+         Combine A,B            C, AB+
*         Combine AB+,C          AB+C*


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

Build Postfix:
AB-

Final Stack:
AB-

Final Postfix:
AB-


IMPORTANT:
Operand order must be preserved.

A-B is not equal to B-A.


--------------------------------------------------
TIME COMPLEXITY
--------------------------------------------------

Let N = number of tokens.

1. Every token is visited exactly once.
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

The code uses string concatenation.

Repeated copying of previously constructed
sub-expressions can add character-copying overhead.

The O(N) analysis describes token and stack
operations, not all character-copy operations.

An expression tree or efficient output-building
representation is preferable for strict linear
construction.


--------------------------------------------------
AUXILIARY SPACE COMPLEXITY
--------------------------------------------------

Stack:
Worst-case stack size = O(N).

Final Postfix expression:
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

6. Postfix format places the operator after
   both operands.

7. No precedence calculation is required.

8. Original expression grouping is preserved.

9. No numerical evaluation is performed.

10. Exactly one expression must remain at the end.


--------------------------------------------------
COMMON MISTAKES
--------------------------------------------------

1. Scanning Prefix from Left to Right.

2. Reversing operand order.

3. Building operator + left + right
   instead of left + right + operator.

4. Forgetting to push the combined expression.

5. Accepting multiple expressions at the end.

6. Confusing conversion with evaluation.


--------------------------------------------------
INVALID EXPRESSION EXAMPLES
--------------------------------------------------

Prefix = +A

Invalid:
Only one operand is available.

Prefix = AB

Invalid:
Two expressions remain.

Prefix = +AB

Valid:
One complete expression remains.

Prefix = *+ABC

Valid:
One complete expression remains.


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

I traverse the Prefix expression from
right to left.

Whenever I encounter an operand, I push it.

Whenever I encounter an operator, I pop
the left operand first and then the right operand.

I construct a Postfix expression by placing
the operator after both operands.

I push the combined expression back.

At the end, exactly one expression must remain.

The number of stack operations is linear
in the number of tokens. String copying can
add overhead in this implementation."
--------------------------------------------------
*/
