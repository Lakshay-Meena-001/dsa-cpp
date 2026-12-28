
#include <iostream>
#include <vector>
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
    void solve(TreeNode *root, vector<int> &ans)
    {

        if (root == nullptr)
        {
            return;
        }

        // First traverse left subtree
        solve(root->left, ans);

        // Process current node
        ans.push_back(root->val);

        // Finally traverse right subtree
        solve(root->right, ans);
    }

    vector<int> inorderTraversal(TreeNode *root)
    {

        vector<int> ans;

        solve(root, ans);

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

    Solution obj;

    vector<int> ans = obj.inorderTraversal(root);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
