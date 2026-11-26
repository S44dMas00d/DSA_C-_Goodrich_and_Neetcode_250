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
    TreeNode* sortedArrayToBSTHelper(vector<int>& nums, int i, int j)
    {
        if (i > j) {
            return nullptr;
        }
        int mid = (i + j) / 2;
        TreeNode* new_node = new TreeNode(nums[mid]);
        new_node->left = sortedArrayToBSTHelper(nums, i, mid - 1);
        new_node->right = sortedArrayToBSTHelper(nums, mid + 1, j);
        return new_node;
    }
    TreeNode* sortedArrayToBST(vector<int>& nums)
    {
        return sortedArrayToBSTHelper(nums, 0, static_cast<int>(nums.size() - 1));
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
    {
        TreeNode N2(2);
        TreeNode N3(3);
        TreeNode N5(5);
        TreeNode N8(8);
        TreeNode N13(13);
        TreeNode N21(21);
        TreeNode N34(34);

        // Tree # 1:
        N2.left = &N3;
        N2.right = &N5;
        N3.left = &N8;
        N3.right = &N13;
        N5.left = &N21;
        N5.right = &N34;
    }

    vector<int> vec = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    TreeNode* root_res = Sol.sortedArrayToBST(vec);

    vector<int> res;
    Sol.preorderPrint(root_res, res);
    for (size_t i = 0; i < res.size(); i++) {
        cout << res[i] << endl;
    }

    return 0;
}