
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: VECTOR + CURRENT POINTER

class BrowserHistoryBrute
{
private:
    vector<string> history;
    int current;

public:
    BrowserHistoryBrute(string homepage)
    {
        history.push_back(homepage);
        current = 0;
    }

    void visit(string url)
    {

        // Remove forward history
        history.resize(current + 1);

        // Add new page
        history.push_back(url);

        // Update current position
        current++;
    }

    string back(int steps)
    {

        // Move backward, but not before index 0
        current = max(0, current - steps);

        return history[current];
    }

    string forward(int steps)
    {

        // Move forward, but not beyond last index
        current = min((int)history.size() - 1, current + steps);

        return history[current];
    }
};

// APPROACH 2: SAME VECTOR DESIGN
// Clean interview implementation

class BrowserHistory
{
private:
    vector<string> history;
    int current;

public:
    BrowserHistory(string homepage)
    {
        history = {homepage};
        current = 0;
    }

    void visit(string url)
    {

        // Discard all forward pages
        history.erase(history.begin() + current + 1, history.end());

        history.push_back(url);
        current++;
    }

    string back(int steps)
    {

        current = max(0, current - steps);

        return history[current];
    }

    string forward(int steps)
    {

        current = min(current + steps, (int)history.size() - 1);

        return history[current];
    }
};

// MAIN FUNCTION

int main()
{

    BrowserHistory browser("google.com");

    browser.visit("youtube.com");
    browser.visit("github.com");
    browser.visit("leetcode.com");

    cout << browser.back(1) << endl;
    // github.com

    cout << browser.back(1) << endl;
    // youtube.com

    cout << browser.forward(1) << endl;
    // github.com

    browser.visit("linkedin.com");

    cout << browser.forward(2) << endl;
    // linkedin.com

    cout << browser.back(2) << endl;
    // youtube.com

    cout << browser.back(7) << endl;
    // google.com

    return 0;
}
