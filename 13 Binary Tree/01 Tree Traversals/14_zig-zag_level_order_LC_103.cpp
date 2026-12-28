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
    vector<vector<int>> zigzagLevelOrder(TreeNode *root)
    {

        vector<vector<int>> ans;

        if (root == nullptr)
        {
            return ans;
        }

        queue<TreeNode *> q;
        q.push(root);

        bool leftToRight = true;

        while (!q.empty())
        {

            int size = q.size();

            vector<int> level(size);

            for (int i = 0; i < size; i++)
            {

                TreeNode *node = q.front();
                q.pop();

                int index;

                if (leftToRight)
                {
                    index = i;
                }
                else
                {
                    index = size - 1 - i;
                }

                level[index] = node->val;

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

            leftToRight = !leftToRight;
        }

        return ans;
    }

    vector<vector<int>> zigzagLevelOrder2Stack(TreeNode *root)
    {

        vector<vector<int>> ans;

        if (root == nullptr)
        {
            return ans;
        }

        stack<TreeNode *> currentLevel;
        stack<TreeNode *> nextLevel;

        currentLevel.push(root);

        bool leftToRight = true;

        while (!currentLevel.empty())
        {

            vector<int> level;

            while (!currentLevel.empty())
            {

                TreeNode *node = currentLevel.top();
                currentLevel.pop();

                level.push_back(node->val);

                if (leftToRight)
                {

                    if (node->left != nullptr)
                    {
                        nextLevel.push(node->left);
                    }

                    if (node->right != nullptr)
                    {
                        nextLevel.push(node->right);
                    }
                }
                else
                {

                    if (node->right != nullptr)
                    {
                        nextLevel.push(node->right);
                    }

                    if (node->left != nullptr)
                    {
                        nextLevel.push(node->left);
                    }
                }
            }

            ans.push_back(level);

            swap(currentLevel, nextLevel);

            leftToRight = !leftToRight;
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

    vector<vector<int>> ans = sol.zigzagLevelOrder(root);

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