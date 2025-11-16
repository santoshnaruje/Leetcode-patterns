/**
 *
 * Problem:
 * Given a binary tree and a number sequence, find if the sequence is present as a
 * root-to-leaf path in the given tree.
 * https://leetcode.com/problems/check-if-a-string-is-a-valid-sequence-from-root-to-leaves-path-in-a-binary-tree/
 *
 * Example 1:
 * Input: [1, 7, 9, null, null, 2, 9], [1, 9, 9]
 * Output: true
 *
 * Example 2:
 * Input: [1, 0, 1, null, 1, 6, 5], [1, 0, 7]
 * Output: false
 *
 *
 * Time: O(n)
 * Space: O(h) <- recursion stack
 *
 * @param TreeNode* root
 * @param vector<int> sequence
 * @return bool
 */
#include "_utils.h"
#include <iostream>

using namespace std;

bool traverse(TreeNode* node, vector<int>& sequence, int curIndex) {
  /**
   * Similar as 112_path-sum, but here we need to check more invalid conditions:
   *  * `curIndex` can't be larger than the `sequence` length
   *  * `curIndex` of sequence must be equal to the current node value
   */
  if (!node || curIndex >= sequence.size() || sequence[curIndex] != node->val) {
    return false;
  }
  if (!node->left && !node->right) {
    /**
     * When we reach the leaf node, the sequence must also be ended, otherwise
     * it's also invalid.
     */
    return curIndex == sequence.size() - 1;
  }

  return (
    traverse(node->left, sequence, curIndex + 1) ||
    traverse(node->right, sequence, curIndex + 1)
  );
}

bool hasPathWithGiveSequence(TreeNode* root, vector<int>& sequence) {
  if (!root) {
    return sequence.empty();
  }
  return traverse(root, sequence, 0);
}

// Test
int main() {
  vector<int> arr1 = {1, 7, 9, -1, -1, 2, 9};
  TreeNode* tree1 = buildTreeBFS(arr1);
  vector<int> seq1 = {1, 9, 9};
  cout << (hasPathWithGiveSequence(tree1, seq1) ? "true" : "false") << endl; // true
  
  vector<int> arr2 = {1, 0, 1, -1, 1, 6, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  vector<int> seq2 = {1, 0, 7};
  cout << (hasPathWithGiveSequence(tree2, seq2) ? "true" : "false") << endl; // false
  
  return 0;
}

