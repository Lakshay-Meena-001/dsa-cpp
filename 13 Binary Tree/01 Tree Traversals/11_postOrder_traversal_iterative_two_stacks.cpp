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
    vector<int> postorderTraversal(TreeNode *root)
    {
        vector<int> ans;

        if (root == nullptr)
        {
            return ans;
        }

        stack<TreeNode *> st1;
        stack<TreeNode *> st2;

        st1.push(root);

        while (!st1.empty())
        {
            TreeNode *curr = st1.top();
            st1.pop();

            st2.push(curr);

            if (curr->left != nullptr)
            {
                st1.push(curr->left);
            }

            if (curr->right != nullptr)
            {
                st1.push(curr->right);
            }
        }

        while (!st2.empty())
        {
            ans.push_back(st2.top()->val);
            st2.pop();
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

First stack traversal:
Root -> Right -> Left

Second stack reverses this order:
Left -> Right -> Root

Dry run:

First stack processing order:
1 -> 3 -> 7 -> 6 -> 2 -> 5 -> 4

Second stack popping order:
4 -> 5 -> 2 -> 6 -> 7 -> 3 -> 1

Time Complexity:
O(N), every node is pushed and popped once
across the two stacks.

Auxiliary Space:
O(N), because two stacks store tree nodes.

Important:
Push LEFT first, then RIGHT into st1.
Because stack is LIFO, RIGHT gets processed first.

The second stack reverses the resulting order
to produce Postorder.
*/