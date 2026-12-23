
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string countOfAtoms(string formula)
    {

        // Each map represents one level of the formula.
        // Ordered map automatically keeps atom names sorted.
        stack<map<string, int>> st;

        st.push({});

        int n = formula.size();
        int i = 0;

        while (i < n)
        {

            // Start a new nested group.
            if (formula[i] == '(')
            {
                st.push({});
                i++;
            }

            // Finish the current group and merge it into its parent.
            else if (formula[i] == ')')
            {

                map<string, int> group = st.top();
                st.pop();

                i++;

                // Read the multiplier after the closing bracket.
                int multiplier = 0;

                while (i < n && isdigit(static_cast<unsigned char>(formula[i])))
                {
                    multiplier = multiplier * 10 + (formula[i] - '0');
                    i++;
                }

                // No explicit multiplier means 1.
                if (multiplier == 0)
                {
                    multiplier = 1;
                }

                // Add the multiplied group counts to the parent map.
                for (auto &[atom, count] : group)
                {
                    st.top()[atom] += count * multiplier;
                }
            }

            // Read an atom name and its optional count.
            else
            {

                string atom;

                // Every atom starts with an uppercase letter.
                atom += formula[i];
                i++;

                // Remaining lowercase letters belong to the same atom.
                while (i < n &&
                       islower(static_cast<unsigned char>(formula[i])))
                {
                    atom += formula[i];
                    i++;
                }

                // Read the optional atom count.
                int count = 0;

                while (i < n &&
                       isdigit(static_cast<unsigned char>(formula[i])))
                {
                    count = count * 10 + (formula[i] - '0');
                    i++;
                }

                // If no count is specified, use 1.
                if (count == 0)
                {
                    count = 1;
                }

                st.top()[atom] += count;
            }
        }

        // The outermost map contains the complete atom counts.
        string answer;

        for (auto &[atom, count] : st.top())
        {

            answer += atom;

            // Count 1 is omitted from the output.
            if (count > 1)
            {
                answer += to_string(count);
            }
        }

        return answer;
    }
};

int main()
{

    Solution sol;

    vector<string> tests = {
        "H2O",
        "Mg(OH)2",
        "K4(ON(SO3)2)2",
        "Be32",
        "((H)2O)3"};

    for (string formula : tests)
    {
        cout << formula << " -> "
             << sol.countOfAtoms(formula) << endl;
    }

    return 0;
}
