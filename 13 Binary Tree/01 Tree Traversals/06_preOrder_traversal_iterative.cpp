
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {

        vector<int> ans;

        if (root == nullptr) {
            return ans;
        }

        stack<TreeNode*> st;

        st.push(root);

        while (!st.empty()) {

            TreeNode* curr = st.top();
            st.pop();

            // Process current node
            ans.push_back(curr->val);

            // Push right first
            if (curr->right != nullptr) {
                st.push(curr->right);
            }

            // Push left second
            if (curr->left != nullptr) {
                st.push(curr->left);
            }
        }

        return ans;
    }
};

int main() {

    TreeNode* root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    Solution obj;

    vector<int> ans = obj.preorderTraversal(root);

    for (int x : ans) {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
