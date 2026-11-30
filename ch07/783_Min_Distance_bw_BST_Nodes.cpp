#include <iostream>
#include <limits>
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
    int minDiffInBST(TreeNode* root)
    {
        vector<int> sortedArr;
        inorderPrint(root, sortedArr);
        int smallest_diff = numeric_limits<int>::max();
        int i = 1;
        int len = static_cast<int>(sortedArr.size());
        while (i < len) {
            int new_diff = sortedArr[i] - sortedArr[i - 1];
            if (new_diff < smallest_diff) {
                smallest_diff = new_diff;
            }
            i++;
        }
        return smallest_diff;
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

    TreeNode* root1 = new TreeNode(4);

    root1->left = new TreeNode(2);
    root1->right = new TreeNode(6);

    root1->left->left = new TreeNode(1);
    root1->left->right = new TreeNode(3);

    TreeNode* root2 = new TreeNode(1);

    root2->left = new TreeNode(0);
    root2->right = new TreeNode(48);

    root2->right->left = new TreeNode(12);
    root2->right->right = new TreeNode(49);

    TreeNode* root3 = new TreeNode(27);
    root3->right = new TreeNode(34);
    root3->right->right = new TreeNode(58);
    root3->right->right->left = new TreeNode(50);
    root3->right->right->left->left = new TreeNode(44);

    // vector<int> res;
    // Sol.inorderPrint(root3, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    cout << Sol.minDiffInBST(root3) << endl;

    return 0;
}