#include <iostream>
#include <set>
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
public:
    void minimumOperationsHelper(TreeNode* node, int depth,
        vector<vector<TreeNode*>>& nodePtrLevelsVec)
    {
        if (!node) {
            return;
        }
        if (depth >= static_cast<int>(nodePtrLevelsVec.size())) {
            nodePtrLevelsVec.push_back({});
        }
        nodePtrLevelsVec[depth].push_back(node);
        minimumOperationsHelper(node->left, depth + 1, nodePtrLevelsVec);
        minimumOperationsHelper(node->right, depth + 1, nodePtrLevelsVec);
        return;
    }

    int bubbleSortPtrVec(vector<TreeNode*>& nodePtrVec, int& opCount)
    {
        if (nodePtrVec.size() <= 1) {
            return 0;
        }
        set<pair<int, int>> swaps_set;
        size_t j = nodePtrVec.size() - 1;
        while (j >= 1) {
            size_t i = 0;
            int currTracker = 0;
            while (i < j) {
                if (nodePtrVec[i]->val > nodePtrVec[i + 1]->val) {
                    if ((swaps_set.find({ nodePtrVec[i + 1]->val, nodePtrVec[i]->val })
                            == swaps_set.end())
                        && (currTracker != nodePtrVec[i]->val)) {
                        swaps_set.insert({ nodePtrVec[i + 1]->val, nodePtrVec[i]->val });
                        currTracker = nodePtrVec[i]->val;
                        opCount++;
                    }
                    int temp = nodePtrVec[i]->val;
                    nodePtrVec[i]->val = nodePtrVec[i + 1]->val;
                    nodePtrVec[i + 1]->val = temp;
                }
                i++;
            }
            j--;
        }
        return opCount;
    }

    void insertionSortPtrVec(vector<TreeNode*>& nodePtrVec, int& opCount)
    {
        if (nodePtrVec.size() <= 1) {
            return;
        }
        for (size_t i = 1; i < nodePtrVec.size(); i++) {
            int currVal = nodePtrVec[i]->val;
            int trackCurr = nodePtrVec[0]->val;
            int j = i - 1;
            while ((j >= 0) && (nodePtrVec[j]->val > currVal)) {
                nodePtrVec[j + 1]->val = nodePtrVec[j]->val;
                if (trackCurr != currVal) {
                    opCount++;
                    trackCurr = currVal;
                }
                j--;
            }
            nodePtrVec[j + 1]->val = currVal;
        }
        return;
    }

    int minimumOperations(TreeNode* root)
    {
        vector<vector<TreeNode*>> result;
        minimumOperationsHelper(root, 0, result);
        int swapOpsCount = 0;
        for (size_t i = 0; i < result.size(); i++) {
            // insertionSortPtrVec(result[i], swapOpsCount);
            bubbleSortPtrVec(result[i], swapOpsCount);
        }
        return swapOpsCount;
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

    // vector<TreeNode*> vec = { &N5, &N1, &N4, &N2 };
    // int res = 0;
    // Sol.bubbleSortPtrVec(vec, res);

    // Tree 2
    N1.left = &N3;
    N1.right = &N2;
    N3.left = &N7;
    N3.right = &N6;
    N2.left = &N5;
    N2.right = &N4;

    // Tree 1
    // {
    //     N1.left = &N4;
    //     N1.right = &N3;
    //     N4.left = &N7;
    //     N4.right = &N6;
    //     N3.left = &N8;
    //     N3.right = &N5;
    //     N8.left = &N9;
    //     N5.left = &N10;
    // }

    // vector<int> res;
    // Sol.preorderPrint(resRootNode, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    int res = Sol.minimumOperations(&N1);
    cout << res << endl;
    return 0;
}