
#include <bits/stdc++.h>
using namespace std;

int calPoints(vector<string> &operations)
{

    // Vector ko stack ki tarah use karenge.
    vector<int> scores;

    for (string op : operations)
    {

        if (op == "C")
        {
            // Last valid score cancel karo.
            scores.pop_back();
        }
        else if (op == "D")
        {
            // Last score ka double add karo.
            int lastScore = scores.back();
            scores.push_back(2 * lastScore);
        }
        else if (op == "+")
        {
            // Last two valid scores ka sum add karo.
            int lastScore = scores.back();
            int secondLastScore = scores[scores.size() - 2];

            scores.push_back(lastScore + secondLastScore);
        }
        else
        {
            // Normal integer score add karo.
            scores.push_back(stoi(op));
        }
    }

    // Saare valid scores ka total.
    int total = 0;

    for (int score : scores)
    {
        total += score;
    }

    return total;
}

int main()
{

    vector<string> operations = {"5", "2", "C", "D", "+"};

    int answer = calPoints(operations);

    cout << "Final Score: " << answer << endl;

    return 0;
}
