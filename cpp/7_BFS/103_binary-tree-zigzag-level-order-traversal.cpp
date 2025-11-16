/**
 *
 * Problem:
 * Given a binary tree, populate an array to represent its zigzag level order
 * traversal. You should populate the values of all nodes of the first level from
 * left to right, then right to left for the next level and keep alternating in the
 * same manner for the following levels.
 * https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 5, 6, 7]
 * Output: [[1], [3, 2], [4, 5, 6, 7]]
 *
 * Example 2:
 * Input: [12, 7, 1, null, 9, 10, 5, null, null, 20, 17]
 * Output: [[12], [1, 7], [9, 10, 5], [17, 20]]
 *
 * Time: O(n)
 * Space: O(n)
 *
 * @param TreeNode* root
 * @return vector<vector<int>>
 */
#include "_utils.h"
#include <queue>
#include <algorithm>
#include <iostream>

using namespace std;

vector<vector<int>> zigzagLevelOrderTraverse(TreeNode* root) {
  if (!root) {
    return {};
  }

  vector<vector<int>> result;
  queue<TreeNode*> levelNodes;
  levelNodes.push(root);
  bool leftToRight = true;
  while (!levelNodes.empty()) {
    int levelLength = levelNodes.size();
    vector<int> values;
    for (int i = 0; i < levelLength; i++) {
      TreeNode* node = levelNodes.front();
      levelNodes.pop();
      /**
       * Similar as 102_binary-tree-level-order-traversal, the only difference is
       * here we need to maintain another flag to decide the order, if the order is
       * from left to right, use `push_back` to add at the end, otherwise use `insert`
       * to add the start. Then flip the flag after each level.
       */
      if (leftToRight) {
        values.push_back(node->val);
      } else {
        values.insert(values.begin(), node->val);
      }
      if (node->left) {
        levelNodes.push(node->left);
      }
      if (node->right) {
        levelNodes.push(node->right);
      }
    }
    result.push_back(values);
    leftToRight = !leftToRight;
  }
  return result;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  vector<vector<int>> result1 = zigzagLevelOrderTraverse(tree1);
  for (auto& level : result1) {
    for (int val : level) {
      cout << val << " ";
    }
    cout << endl;
  } // [[1], [3, 2], [4, 5, 6, 7]]
  
  vector<int> arr2 = {12, 7, 1, -1, 9, 10, 5, -1, -1, 20, 17};
  TreeNode* tree2 = buildTreeBFS(arr2);
  vector<vector<int>> result2 = zigzagLevelOrderTraverse(tree2);
  for (auto& level : result2) {
    for (int val : level) {
      cout << val << " ";
    }
    cout << endl;
  } // [[12], [1, 7], [9, 10, 5], [17, 20]]
  
  return 0;
}

