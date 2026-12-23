
/*
Question:
Convert a Postfix expression into an Infix expression
using a Stack.

Input:
Postfix = "ABC*+"

Output:
Infix = "(A+(B*C))"


--------------------------------------------------
CORE CONCEPT
--------------------------------------------------

Postfix:
Operator comes after its operands.

Example:
AB+

Infix:
Operator comes between its operands.

Example:
(A+B)


Example:
Postfix = ABC*+

Meaning:
A + (B*C)

Infix:
(A+(B*C))


--------------------------------------------------
APPROACH
--------------------------------------------------

1. Create a stack of strings.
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
      (left operator right)
8. Push the combined expression.
9. After traversal, exactly one expression
   must remain in the stack.
10. Return that expression.


--------------------------------------------------
IMPORTANT RULES
--------------------------------------------------

1. Operand:
   Push into stack.

2. Operator:
   Pop two expressions.

3. First Pop:
   RIGHT operand.

4. Second Pop:
   LEFT operand.

5. Combination:
   (left operator right)

6. Parentheses:
   Add parentheses to preserve grouping.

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
// FUNCTION 2: postfixToInfix()
// --------------------------------------------------

// Converts Postfix into Infix.
//
// Data Structure:
// stack<string>
//
// Why string?
// Because every stack element represents
// a complete expression.
//
// Traversal:
// Left to Right.

string postfixToInfix(string postfix)
{
    stack<string> st;

    // Traverse the expression from left to right.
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
            // A binary operator requires two operands
            // or two previously constructed expressions.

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


            // Construct a new Infix expression.

            string combined =
                "(" + left + ch + right + ")";


            // Push the complete expression back.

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
    string postfix = "ABC*+";

    string infix = postfixToInfix(postfix);

    cout << "Postfix : " << postfix << endl;

    cout << "Infix   : " << infix << endl;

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
We are reconstructing the expression.
We are NOT calculating its numerical value.


--------------------------------------------------
DETAILED DRY RUN
--------------------------------------------------

Input:
A B C * +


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
Token = C

C is an operand.

Action:
Push C.

Stack:
A, B, C


STEP 4:
Token = *

* is an operator.

Two expressions are available.

First Pop:
C

C is the RIGHT operand.

Second Pop:
B

B is the LEFT operand.

Combine:

(B*C)

Push the combined expression.

Stack:
A, (B*C)


STEP 5:
Token = +

+ is an operator.

Two expressions are available.

First Pop:
(B*C)

This is the RIGHT operand.

Second Pop:
A

This is the LEFT operand.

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

Final Infix:

(A+(B*C))


--------------------------------------------------
VISUAL DRY RUN
--------------------------------------------------

Token     Operation           Stack
--------------------------------------------
A         Push A              A
B         Push B              A, B
C         Push C              A, B, C
*         Combine B,C         A, (B*C)
+         Combine A,(B*C)     (A+(B*C))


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
B = Right operand

Second pop:
A = Left operand

Combine:
(A-B)

Final Stack:
(A-B)

Final Infix:
(A-B)


IMPORTANT:
If we reverse the operands, we get (B-A),
which is a completely different expression.

Operand order must never be reversed.


--------------------------------------------------
TIME COMPLEXITY
--------------------------------------------------

Let N = number of tokens.

1. Every token is visited once.
   O(N)

2. Every operand is pushed once.
   O(N) total

3. Every operator pops two expressions
   and pushes one combined expression.

The total number of stack operations is O(N).

Therefore:

Time Complexity = O(N)

Important Implementation Detail:

The code uses std::string concatenation.

For deeply nested expressions, repeatedly copying
previously constructed strings can make the actual
character-copying cost greater than O(N).

The O(N) analysis describes token/stack operations.

For strict linear-time construction, an expression
tree or efficient output-building representation
is preferable.


--------------------------------------------------
AUXILIARY SPACE COMPLEXITY
--------------------------------------------------

Stack:
In the worst case, it may contain O(N) expressions.

The final reconstructed expression:
O(N) characters.

Therefore:

Auxiliary Space Complexity = O(N)

This excludes the input string.


--------------------------------------------------
IMPORTANT OBSERVATIONS
--------------------------------------------------

1. Postfix is scanned from Left to Right.

2. Operands are pushed directly into stack.

3. Operators consume two expressions.

4. First popped expression is RIGHT operand.

5. Second popped expression is LEFT operand.

6. Every operator creates a larger expression.

7. Parentheses preserve the original grouping.

8. No precedence calculation is required.

9. No numerical evaluation is performed.

10. A valid expression leaves exactly one
    expression in the stack.


--------------------------------------------------
COMMON MISTAKES
--------------------------------------------------

1. Using stack<char> instead of stack<string>
   for reconstructed expressions.

2. Reversing the operand order.

3. Popping only one operand for a binary operator.

4. Forgetting to push the combined expression.

5. Forgetting parentheses.

6. Accepting multiple expressions remaining
   at the end.

7. Confusing conversion with evaluation.


--------------------------------------------------
INVALID EXPRESSION EXAMPLES
--------------------------------------------------

Postfix = A+

Invalid:
The operator does not have two operands.

Postfix = AB

Invalid:
Two separate expressions remain.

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
- Parentheses in reconstructed output.

It does not fully support:
- Multi-digit numbers as separate tokens.
- Decimal numbers.
- Unary operators.
- Strict mathematical grammar validation.

For those cases, use tokenization and
a more complete expression parser.


--------------------------------------------------
INTERVIEW EXPLANATION
--------------------------------------------------

"I use a stack of strings.

I traverse the Postfix expression from
left to right.

Whenever I encounter an operand, I push it.

Whenever I encounter an operator, I pop
the right operand first and then the left operand.

I combine both into a parenthesized Infix
sub-expression and push it back.

At the end, exactly one expression must remain.

The stack operations are linear in the number
of tokens. String copying can add overhead
in this implementation."
--------------------------------------------------
*/
