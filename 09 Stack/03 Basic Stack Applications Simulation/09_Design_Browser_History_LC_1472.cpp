
#include <bits/stdc++.h>
using namespace std;

class BrowserHistory
{

private:
    stack<string> backStack;
    stack<string> forwardStack;

    string current;

public:
    BrowserHistory(string homepage)
    {
        current = homepage;
    }

    void visit(string url)
    {

        // Save current page in back history.
        backStack.push(current);

        // Open the new page.
        current = url;

        // Visiting a new page clears forward history.
        while (!forwardStack.empty())
        {
            forwardStack.pop();
        }
    }

    string back(int steps)
    {

        while (steps > 0 && !backStack.empty())
        {

            // Move current page to forward history.
            forwardStack.push(current);

            // Go to previous page.
            current = backStack.top();
            backStack.pop();

            steps--;
        }

        return current;
    }

    string forward(int steps)
    {

        while (steps > 0 && !forwardStack.empty())
        {

            // Save current page in back history.
            backStack.push(current);

            // Move to next page.
            current = forwardStack.top();
            forwardStack.pop();

            steps--;
        }

        return current;
    }
};

int main()
{

    BrowserHistory browser("leetcode.com");

    browser.visit("google.com");
    browser.visit("facebook.com");
    browser.visit("youtube.com");

    cout << "Back 1: "
         << browser.back(1) << endl;

    cout << "Back 1: "
         << browser.back(1) << endl;

    cout << "Forward 1: "
         << browser.forward(1) << endl;

    browser.visit("linkedin.com");

    cout << "Forward 2: "
         << browser.forward(2) << endl;

    cout << "Back 2: "
         << browser.back(2) << endl;

    cout << "Back 7: "
         << browser.back(7) << endl;

    return 0;
}
