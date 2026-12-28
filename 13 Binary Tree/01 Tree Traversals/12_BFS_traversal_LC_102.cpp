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

            ans.push_back(level);
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }

    
    vector<vector<int>> levelOrder(TreeNode *root)
    {

        vector<vector<int>> ans;

        if (root == nullptr)
        {
            return ans;
        }

        queue<TreeNode *> q;
        q.push(root);

        while (!q.empty())
        {

            // Number of nodes in current level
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

            ans.push_back(level);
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

    vector<vector<int>> ans = sol.levelOrder(root);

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