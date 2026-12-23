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
    vector<int> preorderTraversal(TreeNode *root)
    {
        vector<int> ans;

        if (root == nullptr)
        {
            return ans;
        }

        stack<TreeNode *> st;
        st.push(root);

        while (!st.empty())
        {
            TreeNode *curr = st.top();
            st.pop();

            ans.push_back(curr->val);

            if (curr->right != nullptr)
            {
                st.push(curr->right);
            }

            if (curr->left != nullptr)
            {
                st.push(curr->left);
            }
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

    vector<int> ans = obj.preorderTraversal(root);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}

/*
Pattern:
Root -> Left -> Right

Dry run:
1. Push root 1.
2. Pop 1, process 1. Push 3, then 2.
3. Pop 2, process 2. Push 5, then 4.
4. Pop 4, process 4.
5. Pop 5, process 5.
6. Pop 3, process 3. Push 7, then 6.
7. Pop 6, process 6.
8. Pop 7, process 7.

Output:
1 2 4 5 3 6 7

Time Complexity:
O(N), every node is pushed and popped once.

Auxiliary Space:
O(N) worst case, due to the explicit stack.

Important:
Push RIGHT first, LEFT second.
Stack is LIFO, so LEFT gets processed first.

If you push LEFT first and RIGHT second,
the traversal order will become incorrect.
*/