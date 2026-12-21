
#include <bits/stdc++.h>
using namespace std;

string simplifyPath(string path)
{

    // Stack stores valid directory names.
    vector<string> st;

    stringstream ss(path);
    string component;

    // Split path using '/' separator.
    while (getline(ss, component, '/'))
    {

        // Ignore empty components and current directory.
        if (component.empty() || component == ".")
        {
            continue;
        }

        // Move to parent directory.
        else if (component == "..")
        {

            // Cannot move above root.
            if (!st.empty())
            {
                st.pop_back();
            }
        }

        // Normal directory name.
        else
        {
            st.push_back(component);
        }
    }

    // Reconstruct the canonical path.
    string result = "";

    for (string dir : st)
    {
        result += "/" + dir;
    }

    // Empty stack means root directory.
    if (result.empty())
    {
        return "/";
    }

    return result;
}

int main()
{

    string path = "/home//user/../documents/./file.txt";

    string answer = simplifyPath(path);

    cout << "Original Path: " << path << endl;
    cout << "Simplified Path: " << answer << endl;

    return 0;
}
