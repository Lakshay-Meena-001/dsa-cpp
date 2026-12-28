
#include <iostream>
#include <vector>
#include <stack>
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

            // Push left first
            if (curr->left != nullptr)
            {
                st1.push(curr->left);
            }

            // Push right second
            if (curr->right != nullptr)
            {
                st1.push(curr->right);
            }
        }

        // Reverse the processing order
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
