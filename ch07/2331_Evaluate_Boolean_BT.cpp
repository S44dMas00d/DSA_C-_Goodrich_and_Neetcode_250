#include <iostream>
#include <vector>

using namespace std;
// Definition for a Node.
// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode()
        : val(0)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x)
        : val(x)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x)
        , left(left)
        , right(right)
    {
    }
};

class Solution {
public:
    bool evaluateTree(TreeNode* node)
    {
        if (!node->left && !node->right) {
            return node->val == 1 ? true : false;
        }
        bool left_res = evaluateTree(node->left);
        bool right_res = evaluateTree(node->right);
        if (node->val == 2) {
            return left_res || right_res;
        }
        return left_res && right_res;
    }

    void preorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        res.push_back(node->val);
        preorderPrint(node->left, res);
        preorderPrint(node->right, res);
    }

    void postorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        postorderPrint(node->left, res);
        postorderPrint(node->right, res);
        res.push_back(node->val);
    }

    void inorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        inorderPrint(node->left, res);
        res.push_back(node->val);
        inorderPrint(node->right, res);
    }
};

int main()
{

    Solution Sol;

    TreeNode* root2 = new TreeNode(0);

    TreeNode* root1 = new TreeNode(2);

    root1->left = new TreeNode(1);
    root1->right = new TreeNode(3);

    root1->right->left = new TreeNode(0);
    root1->right->right = new TreeNode(1);

    bool resbool = Sol.evaluateTree(root1);

    cout << resbool << endl;

    // vector<int> res;
    // Sol.preorderPrint(root_res, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    return 0;
}