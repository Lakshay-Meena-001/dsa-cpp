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
    vector<int> inorderTraversal(TreeNode *root)
    {
        vector<int> ans;
        stack<TreeNode *> st;

        TreeNode *curr = root;

        while (curr != nullptr || !st.empty())
        {

            while (curr != nullptr)
            {
                st.push(curr);
                curr = curr->left;
            }

            curr = st.top();
            st.pop();

            ans.push_back(curr->val);

            curr = curr->right;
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
1. Push 1, 2, 4.
2. Pop 4, process 4.
3. Pop 2, process 2.
4. Move to 2's right child (5).
5. Pop 5, process 5.
6. Pop 1, process 1.
7. Move to 1's right child (3).
8. Process 6, 3, 7.

Output:
4 2 5 1 6 3 7

Time Complexity:
O(N), every node is pushed and popped once.

Auxiliary Space:
O(H), where H is tree height.
Worst case: O(N) for a skewed tree.
Balanced tree: O(log N).

Important:
The outer loop condition checks both:
- curr != nullptr: nodes are still available to explore.
- !st.empty(): previously visited ancestors are waiting to be processed.

Do not use only while(curr != nullptr), because
you must return to previously stored ancestors.
*/