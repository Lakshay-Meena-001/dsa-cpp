
#include <bits/stdc++.h>
using namespace std;

// Supported binary operators.
bool isOperator(const string &token)
{
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "%";
}

// Check non-negative integer token.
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

// Split expression into tokens.
vector<string> tokenize(const string &expression)
{

    vector<string> tokens;
    string token;

    istringstream iss(expression);

    while (iss >> token)
    {
        tokens.push_back(token);
    }

    return tokens;
}

// ------------------------------------------------------------
// POSTFIX VALIDATION
// Scan Left -> Right
// ------------------------------------------------------------

bool isValidPostfix(const string &expression)
{

    vector<string> tokens = tokenize(expression);

    if (tokens.empty())
    {
        return false;
    }

    int depth = 0;

    for (const string &token : tokens)
    {

        if (isNumber(token))
        {

            depth++;
        }

        else if (isOperator(token))
        {

            // Binary operator needs two operands.
            if (depth < 2)
            {
                return false;
            }

            // Consume two values, produce one result.
            depth--;
        }

        else
        {

            return false;
        }
    }

    // Exactly one final expression must remain.
    return depth == 1;
}

// ------------------------------------------------------------
// PREFIX VALIDATION
// Scan Right -> Left
// ------------------------------------------------------------

bool isValidPrefix(const string &expression)
{

    vector<string> tokens = tokenize(expression);

    if (tokens.empty())
        return false;

    int depth = 0;

    for (int i = static_cast<int>(tokens.size()) - 1; i >= 0; i--)
    {

        const string &token = tokens[i];

        if (isNumber(token))
        {

            depth++;
        }

        else if (isOperator(token))
        {

            if (depth < 2)
            {
                return false;
            }

            depth--;
        }

        else
        {

            return false;
        }
    }

    return depth == 1;
}

// ------------------------------------------------------------
// DRIVER
// ------------------------------------------------------------

int main()
{

    vector<string> postfixTests = {
        "2 3 +",
        "2 3 4 + *",
        "2 +",
        "2 3",
        "2 3 + 4"};

    cout << "POSTFIX VALIDATION\n";

    for (const string &expression : postfixTests)
    {

        cout << expression << " -> ";

        cout << (isValidPostfix(expression)
                     ? "Valid"
                     : "Invalid")
             << '\n';
    }

    vector<string> prefixTests = {
        "+ 2 3",
        "* + 2 3 4",
        "+ 2",
        "2 3",
        "+ 2 3 4"};

    cout << "\nPREFIX VALIDATION\n";

    for (const string &expression : prefixTests)
    {

        cout << expression << " -> ";

        cout << (isValidPrefix(expression)
                     ? "Valid"
                     : "Invalid")
             << '\n';
    }

    return 0;
}

/*
    TIME:
        O(N) tokens.

    SPACE:
        O(N) for tokenization.
        O(1) additional validation state.

    IMPORTANT:
        These functions validate only structural syntax
        for binary prefix/postfix expressions.

        They do not evaluate arithmetic or support
        unary operators, floating-point values,
        or other custom grammar rules.
*/
