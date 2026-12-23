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
    void postorder(TreeNode *root, vector<int> &ans)
    {
        if (root == nullptr)
        {
            return;
        }

        postorder(root->left, ans);

        postorder(root->right, ans);

        ans.push_back(root->val);
    }

    vector<int> postorderTraversal(TreeNode *root)
    {
        vector<int> ans;
        postorder(root, ans);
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

    vector<int> ans = obj.postorderTraversal(root);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}

/*
Pattern:
Left -> Right -> Root

Dry run:
4 -> 5 -> 2 -> 6 -> 7 -> 3 -> 1

Time Complexity:
O(N), because every node is visited exactly once.

Auxiliary Space:
O(H), due to recursive call stack.

Balanced tree: O(log N)
Skewed tree: O(N)

Important:
In Postorder, a node is processed only after both its
left and right subtrees have been traversed.

This is useful when a parent depends on results from
its children, such as calculating tree height or deleting a tree.
*/