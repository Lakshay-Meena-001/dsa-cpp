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
    void inorder(TreeNode *root, vector<int> &ans)
    {
        if (root == nullptr)
        {
            return;
        }

        inorder(root->left, ans);

        ans.push_back(root->val);

        inorder(root->right, ans);
    }

    vector<int> inorderTraversal(TreeNode *root)
    {
        vector<int> ans;
        inorder(root, ans);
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

/*
Pattern:
Left -> Root -> Right

Dry run:
4 -> 2 -> 5 -> 1 -> 6 -> 3 -> 7

Time Complexity:
O(N), because every node is visited exactly once.

Auxiliary Space:
O(H), due to recursive call stack.
H = height of the tree.

Balanced tree: O(log N)
Skewed tree: O(N)

Important:
Inorder traversal of a general Binary Tree is NOT necessarily sorted.
It gives sorted order only when the tree follows BST properties.
*/