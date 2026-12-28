#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int x)
    {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

class Solution
{
public:
    vector<vector<int>> levelOrderBottom(TreeNode *root)
    {

        vector<vector<int>> ans;

        if (root == nullptr)
        {
            return ans;
        }

        queue<TreeNode *> q;
        stack<vector<int>> st;

        q.push(root);

        while (!q.empty())
        {

            int size = q.size();
            vector<int> level;

            for (int i = 0; i < size; i++)
            {

                TreeNode *node = q.front();
                q.pop();

                level.push_back(node->val);

                if (node->left != nullptr)
                {
                    q.push(node->left);
                }

                if (node->right != nullptr)
                {
                    q.push(node->right);
                }
            }

            st.push(level);
        }

        while (!st.empty())
        {

            ans.push_back(st.top());
            st.pop();
        }

        return ans;
    }
};

int main()
{

    TreeNode *root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    Solution sol;

    vector<vector<int>> ans = sol.levelOrderBottom(root);

    for (const auto &level : ans)
    {
        for (int x : level)
        {
            cout << x << " ";
        }
        cout << "\n";
    }

    return 0;
}