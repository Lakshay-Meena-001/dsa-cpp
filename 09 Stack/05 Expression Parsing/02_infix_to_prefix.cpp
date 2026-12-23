
/*
Question:
Convert an Infix expression into a Prefix expression
using a Stack.

Input:
Infix = "A+B*C"

Output:
Prefix = "+A*BC"


Core Concept:

Infix:
Operator is written between operands.
Example: A+B

Prefix:
Operator is written before operands.
Example: +AB

Example:
Infix  = A+B*C
Prefix = +A*BC

Because multiplication has higher precedence than addition.

Prefix conversion technique:

1. Reverse the Infix expression.
2. Swap '(' with ')' and ')' with '('.
3. Convert the modified expression into Postfix.
4. Reverse the generated Postfix expression.

The final result is Prefix.


--------------------------------------------------
APPROACH
--------------------------------------------------

1. Reverse the original Infix expression.
2. Swap all parentheses.
3. Traverse the modified expression from left to right.
4. Store operators in a stack.
5. Add operands directly to the Postfix output.
6. Handle precedence and associativity.
7. Pop remaining operators.
8. Reverse the generated Postfix expression.
9. Return the final Prefix expression.


--------------------------------------------------
IMPORTANT RULES
--------------------------------------------------

1. Operand:
   Directly add to intermediate output.

2. Opening Parenthesis:
   Push into stack.

3. Closing Parenthesis:
   Pop until matching '(' is found.

4. Higher Precedence:
   Pop the operator with higher precedence.

5. Equal Precedence:
   This is the important difference from
   normal Infix to Postfix conversion.

   For the reversed expression:

   Left-associative operators (+, -, *, /, %):
   Do NOT pop an equal-precedence operator.

   Right-associative operator (^):
   Pop an equal-precedence operator.

6. Parentheses:
   Swap them after reversing the expression.

7. Final Step:
   Reverse the intermediate Postfix result.


--------------------------------------------------
CODE
--------------------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;


// --------------------------------------------------
// FUNCTION 1: precedence()
// --------------------------------------------------

// Returns operator precedence.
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
// A^B^C means:
// A^(B^C)

bool isRightAssociative(char op)
{
    return op == '^';
}


// --------------------------------------------------
// FUNCTION 3: reverseAndSwap()
// --------------------------------------------------

// Step 1:
// Reverse the entire expression.
//
// Step 2:
// Swap opening and closing parentheses.
//
// Example:
//
// Original:
// (A+B)*C
//
// Reversed:
// C*)B+A(
//
// After swapping:
// C*(B+A)

string reverseAndSwap(string s)
{
    reverse(s.begin(), s.end());

    for (char &ch : s)
    {
        if (ch == '(')
        {
            ch = ')';
        }
        else if (ch == ')')
        {
            ch = '(';
        }
    }

    return s;
}


// --------------------------------------------------
// FUNCTION 4: infixToPostfixForPrefix()
// --------------------------------------------------

// Converts the reversed-and-swapped expression
// into an intermediate Postfix expression.
//
// IMPORTANT:
// Associativity handling is different from
// normal Infix to Postfix conversion.

string infixToPostfixForPrefix(string s)
{
    stack<char> st;

    string ans = "";

    for (char ch : s)
    {
        if (ch == ' ')
        {
            continue;
        }


        // ------------------------------------------
        // CASE 1: Operand
        // ------------------------------------------

        if (isalnum(static_cast<unsigned char>(ch)))
        {
            ans += ch;
        }


        // ------------------------------------------
        // CASE 2: Opening Parenthesis
        // ------------------------------------------

        else if (ch == '(')
        {
            st.push(ch);
        }


        // ------------------------------------------
        // CASE 3: Closing Parenthesis
        // ------------------------------------------

        else if (ch == ')')
        {
            while (!st.empty() && st.top() != '(')
            {
                ans += st.top();

                st.pop();
            }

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
            while (
                !st.empty() &&
                st.top() != '(' &&
                (
                    precedence(st.top()) > precedence(ch) ||

                    (
                        precedence(st.top()) == precedence(ch) &&
                        isRightAssociative(ch)
                    )
                )
            )
            {
                ans += st.top();

                st.pop();
            }

            st.push(ch);
        }
    }


    // Process remaining operators.

    while (!st.empty())
    {
        ans += st.top();

        st.pop();
    }

    return ans;
}


// --------------------------------------------------
// FUNCTION 5: infixToPrefix()
// --------------------------------------------------

// Main conversion function.
//
// Steps:
// 1. Reverse and swap parentheses.
// 2. Convert into intermediate Postfix.
// 3. Reverse the intermediate result.

string infixToPrefix(string infix)
{
    // Step 1 and Step 2
    string reversed = reverseAndSwap(infix);

    // Step 3
    string postfix = infixToPostfixForPrefix(reversed);

    // Step 4
    reverse(postfix.begin(), postfix.end());

    return postfix;
}


// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

int main()
{
    string infix = "A+B*C";

    string prefix = infixToPrefix(infix);

    cout << "Infix  : " << infix << endl;

    cout << "Prefix : " << prefix << endl;

    return 0;
}


/*
--------------------------------------------------
PATTERN USED
--------------------------------------------------

Stack-Based Expression Conversion

Traversal:
1. Reverse the original expression.
2. Traverse modified expression Left to Right.
3. Reverse the intermediate result.

Data Structures:
1. Stack<char>
2. String

Key Technique:
Reverse + Swap Parentheses + Postfix Conversion + Reverse


--------------------------------------------------
DETAILED DRY RUN
--------------------------------------------------

Input:
A+B*C


STEP 1: REVERSE THE EXPRESSION

Original:
A+B*C

Reversed:
C*B+A


STEP 2: SWAP PARENTHESES

There are no parentheses.

Modified Expression:
C*B+A


STEP 3: CONVERT MODIFIED EXPRESSION TO POSTFIX

Initial State:

Stack  = Empty
Output = Empty


Token 1: C

C is an operand.

Add directly to output.

Stack  = Empty
Output = C


Token 2: *

* is an operator.

Stack is empty.

Push *.

Stack  = *
Output = C


Token 3: B

B is an operand.

Add directly to output.

Stack  = *
Output = CB


Token 4: +

+ is an operator.

Compare stack top with current operator.

Stack Top = *
Current   = +

Precedence(*) = 2
Precedence(+) = 1

Since * has higher precedence:

Pop * into output.

Stack  = Empty
Output = CB*

Now push +.

Stack  = +
Output = CB*


Token 5: A

A is an operand.

Add directly to output.

Stack  = +
Output = CB*A


END OF EXPRESSION

Pop remaining operator +.

Stack  = Empty
Output = CB*A+


Intermediate Postfix:
CB*A+


STEP 4: REVERSE INTERMEDIATE POSTFIX

CB*A+

After reversing:

+A*BC


FINAL PREFIX:

+A*BC


--------------------------------------------------
VISUAL DRY RUN
--------------------------------------------------

Original Infix:
A+B*C

Reversed:
C*B+A

Intermediate Postfix:
CB*A+

Final Prefix:
+A*BC


--------------------------------------------------
IMPORTANT ASSOCIATIVITY DRY RUN
--------------------------------------------------

Example:
A-B+C

Original grouping:
(A-B)+C

Expected Prefix:
+-ABC

Reverse:
C+B-A

Now process:

C -> Output C
+ -> Push +
B -> Output CB
- -> Equal precedence with +

For reversed conversion:
Do NOT pop equal-precedence +.

Push -.

A -> Output CBA

End:
Pop - and then +.

Intermediate Postfix:
CBA-+

Reverse:
+-ABC

Final Prefix:
+-ABC


Example:
A^B^C

Original grouping:
A^(B^C)

Reverse:
C^B^A

For reversed conversion:
Equal-precedence ^ MUST be popped.

Intermediate Postfix:
CB^A^

Reverse:
^A^BC

Final Prefix:
^A^BC


--------------------------------------------------
TIME COMPLEXITY
--------------------------------------------------

Let N = number of characters in the expression.

1. Reverse expression:
   O(N)

2. Swap parentheses:
   O(N)

3. Intermediate Postfix conversion:
   O(N)

4. Reverse intermediate result:
   O(N)

Total:

O(N) + O(N) + O(N) + O(N)

Time Complexity = O(N)


Why is conversion linear?

Every operator is:
- Pushed at most once.
- Popped at most once.

Therefore, total stack operations are O(N).


--------------------------------------------------
AUXILIARY SPACE COMPLEXITY
--------------------------------------------------

1. Reversed expression:
   O(N)

2. Stack:
   O(N)

3. Intermediate Postfix:
   O(N)

4. Final Prefix:
   O(N)

Overall Auxiliary Space Complexity = O(N)

Note:
The input and output storage are included here
because this implementation creates additional
strings during conversion.


--------------------------------------------------
IMPORTANT OBSERVATIONS
--------------------------------------------------

1. Prefix conversion uses reverse-and-swap technique.

2. Parentheses must be swapped after reversal.

3. The intermediate expression is Postfix.

4. The intermediate Postfix must be reversed.

5. Equal-precedence handling changes because
   the expression is reversed.

6. Left-associative operators:
   Do NOT pop on equal precedence.

7. Right-associative operator (^):
   Pop on equal precedence.

8. The original expression's grouping must
   be preserved.

9. This conversion does not evaluate the expression.


--------------------------------------------------
COMMON MISTAKES
--------------------------------------------------

1. Reversing the expression but forgetting
   to swap parentheses.

2. Using normal Infix to Postfix associativity
   rules without adjustment.

3. Forgetting to reverse the intermediate result.

4. Incorrect handling of equal-precedence operators.

5. Applying precedence rules to '(' as an operator.

6. Assuming C++ ^ performs exponentiation.
   It actually performs bitwise XOR.


--------------------------------------------------
LIMITATIONS
--------------------------------------------------

This is a foundational implementation.

Supports:
- Single-character operands.
- Binary operators.
- Parentheses.
- Precedence.
- Associativity.

Does not fully validate:
- Invalid parentheses.
- Unary minus.
- Multi-digit numbers.
- Decimal operands.
- Invalid operator sequences.

For advanced parsing, tokenization and
validation are required.


--------------------------------------------------
INTERVIEW EXPLANATION
--------------------------------------------------

"I use the reverse-and-swap technique.

First, I reverse the Infix expression and
swap opening and closing parentheses.

Then I convert the modified expression into
Postfix using a stack.

Because the expression has been reversed,
the equal-precedence associativity condition
must be adjusted.

Finally, I reverse the intermediate Postfix
expression to obtain Prefix.

Each character is processed a constant number
of times, so time complexity is O(N)."
--------------------------------------------------
*/
