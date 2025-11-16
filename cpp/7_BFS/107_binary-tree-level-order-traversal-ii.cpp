/**
 *
 * Problem:
 * Given a binary tree, populate an array to represent its level-by-level traversal
 * in reverse order, i.e., the lowest level comes first. You should populate the
 * values of all nodes in each level from left to right in separate sub-arrays.
 * https://leetcode.com/problems/binary-tree-level-order-traversal-ii/
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 5, 6, 7]
 * Output: [[4, 5, 6, 7], [2, 3], [1]]
 *
 * Example 2:
 * Input: [12, 7, 1, null, 9, 10, 5]
 * Output: [[9, 10, 5], [7, 1], [12]]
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

vector<vector<int>> reversedLevelOrderTraverse(TreeNode* root) {
  if (!root) {
    return {};
  }

  vector<vector<int>> result;
  queue<TreeNode*> levelNodes;
  levelNodes.push(root);
  while (!levelNodes.empty()) {
    int levelLength = levelNodes.size();
    vector<int> values;
    for (int i = 0; i < levelLength; i++) {
      TreeNode* node = levelNodes.front();
      levelNodes.pop();
      values.push_back(node->val);
      if (node->left) {
        levelNodes.push(node->left);
      }
      if (node->right) {
        levelNodes.push(node->right);
      }
    }
    /**
     * Similar as 102_binary-tree-level-order-traversal, the only difference here
     * is the following line: instead of pushing the values to the end of the array,
     * we use `insert` to add the values to the start of the array.
     */
    result.insert(result.begin(), values);
  }
  return result;
}

vector<vector<int>> reversedLevelOrderTraverseRecursive(TreeNode* root) {
  if (!root) {
    return {};
  }

  vector<vector<int>> result;
  vector<TreeNode*> nodes = {root};
  traverse(nodes, result);
  return result;
}

void traverse(vector<TreeNode*>& nodes, vector<vector<int>>& result) {
  if (nodes.empty()) {
    return;
  }

  int length = nodes.size();
  vector<int> values;
  vector<TreeNode*> nextLevel;
  for (int i = 0; i < length; i++) {
    TreeNode* node = nodes[i];
    values.push_back(node->val);
    if (node->left) {
      nextLevel.push_back(node->left);
    }
    if (node->right) {
      nextLevel.push_back(node->right);
    }
  }
  traverse(nextLevel, result);
  result.push_back(values);
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  vector<vector<int>> result1 = reversedLevelOrderTraverse(tree1);
  for (auto& level : result1) {
    for (int val : level) {
      cout << val << " ";
    }
    cout << endl;
  } // [[4, 5, 6, 7], [2, 3], [1]]
  
  vector<int> arr2 = {12, 7, 1, -1, 9, 10, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  vector<vector<int>> result2 = reversedLevelOrderTraverse(tree2);
  for (auto& level : result2) {
    for (int val : level) {
      cout << val << " ";
    }
    cout << endl;
  } // [[9, 10, 5], [7, 1], [12]]
  
  return 0;
}

