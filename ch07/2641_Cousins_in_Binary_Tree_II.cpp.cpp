#include <iostream>
#include <set>
#include <unordered_map>
#include <utility>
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
private:
    struct par_Node {
        TreeNode* parent;
        TreeNode* node;
    };

public:
    void replaceValueInTreeHelper(TreeNode* node, TreeNode* parNode, int depth,
        vector<vector<par_Node>>& parNodeStructLevelVec)
    {
        if (!node) {
            return;
        }
        if (depth >= static_cast<int>(parNodeStructLevelVec.size())) {
            parNodeStructLevelVec.push_back({});
        }
        parNodeStructLevelVec[depth].emplace_back(par_Node { parNode, node });
        replaceValueInTreeHelper(node->left, node, depth + 1, parNodeStructLevelVec);
        replaceValueInTreeHelper(node->right, node, depth + 1, parNodeStructLevelVec);
        return;
    }

    TreeNode* replaceValueInTree(TreeNode* root)
    {
        vector<vector<par_Node>> parNodeStructLevelVec;
        replaceValueInTreeHelper(root, nullptr, 0, parNodeStructLevelVec);
        unordered_map<TreeNode*, int> parent_sum_map;
        for (auto& level : parNodeStructLevelVec) {
            int levelSum = 0;
            unordered_map<TreeNode*, int> siblingSum;
            for (auto& s : level) {
                levelSum += s.node->val;
                siblingSum[s.parent] += s.node->val;
            }
            for (auto& s : level) {
                parent_sum_map[s.parent] = levelSum - siblingSum[s.parent];
            }
        }

        for (auto& parNodeStructLevel : parNodeStructLevelVec) {
            for (auto& parNodeStruct : parNodeStructLevel) {
                parNodeStruct.node->val = parent_sum_map[parNodeStruct.parent];
            }
        }
        return root;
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

    TreeNode N1(1);
    TreeNode N2(2);
    TreeNode N3(3);
    TreeNode N4(4);
    TreeNode N5(5);
    TreeNode N6(6);
    TreeNode N7(7);
    TreeNode N8(8);
    TreeNode N9(9);
    TreeNode N10(10);

    N5.left = &N4;
    N5.right = &N9;
    N4.left = &N1;
    N4.right = &N10;
    N9.right = &N7;

    TreeNode* resRootNode = Sol.replaceValueInTree(&N5);

    vector<int> res;
    Sol.preorderPrint(resRootNode, res);
    for (size_t i = 0; i < res.size(); i++) {
        cout << res[i] << endl;
    }

    // vector<int> test_arr = { 3, 1, 4, 5, 6, 2 };
    // Sol.quickSortHelper(test_arr, 0, static_cast<int>(test_arr.size()) - 1);
    // for (size_t i = 0; i < test_arr.size(); i++) {
    //     cout << test_arr[i] << endl;
    // }

    return 0;
}