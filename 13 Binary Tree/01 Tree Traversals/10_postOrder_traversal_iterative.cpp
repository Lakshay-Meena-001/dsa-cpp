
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
        stack<TreeNode *> st;

        TreeNode *curr = root;
        TreeNode *prev = nullptr;

        while (curr != nullptr || !st.empty())
        {

            // Keep going left
            if (curr != nullptr)
            {

                st.push(curr);
                curr = curr->left;
            }
            else
            {

                TreeNode *node = st.top();

                // Right subtree is pending
                if (node->right != nullptr && prev != node->right)
                {

                    curr = node->right;
                }
                else
                {

                    // Both subtrees are complete
                    ans.push_back(node->val);

                    st.pop();

                    prev = node;
                }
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

    vector<int> ans = obj.postorderTraversal(root);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
