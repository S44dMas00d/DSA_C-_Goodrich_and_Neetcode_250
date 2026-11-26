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
    void leafSimilarHelper(TreeNode* node, vector<int>& leaf_node_vals)
    {
        if (!node) {
            return;
        }
        if (!node->left && !node->right) {
            leaf_node_vals.push_back(node->val);
        }
        leafSimilarHelper(node->left, leaf_node_vals);
        leafSimilarHelper(node->right, leaf_node_vals);
        return;
    }
    bool leafSimilar(TreeNode* root1, TreeNode* root2)
    {
        vector<int> root1_leaves;
        vector<int> root2_leaves;
        leafSimilarHelper(root1, root1_leaves);
        leafSimilarHelper(root2, root2_leaves);
        return root1_leaves == root2_leaves;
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

    TreeNode* root1 = new TreeNode(3);

    root1->left = new TreeNode(5);
    root1->right = new TreeNode(1);

    root1->left->left = new TreeNode(6);
    root1->left->right = new TreeNode(2);

    root1->right->left = new TreeNode(9);
    root1->right->right = new TreeNode(8);

    root1->left->right->left = new TreeNode(7);
    root1->left->right->right = new TreeNode(4);

    TreeNode* root2 = new TreeNode(3);

    root2->left = new TreeNode(5);
    root2->right = new TreeNode(1);

    root2->left->left = new TreeNode(6);
    root2->left->right = new TreeNode(7);

    root2->right->left = new TreeNode(4);
    root2->right->right = new TreeNode(2);

    root2->right->right->left = new TreeNode(9);
    root2->right->right->right = new TreeNode(8);

    bool resbool = Sol.leafSimilar(root1, root2);

    cout << resbool << endl;

    // vector<int> res;
    // Sol.preorderPrint(root_res, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    return 0;
}