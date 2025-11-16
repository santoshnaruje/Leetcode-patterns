/**
 *
 * Problem:
 * Given an N * N matrix where each row and column is sorted in ascending order, find
 * the Kth smallest element in the matrix.
 * https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/
 *
 * Example 1:
 * Input: Matrix=[
 *  [2, 6, 8],
 *  [3, 7, 10],
 *  [5, 8, 11]
 * ], K=5
 * Output: 7
 * Explanation: The 5th smallest number in the matrix is 7.
 *
 *
 * Time: O((k + n) log(n))
 * Space: O(n) <- for heap
 *
 * @param vector<vector<int>> matrix
 * @param int k
 * @return int
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

struct MatrixItem {
  int value;
  int row;
  int col;
  MatrixItem(int v, int r, int c) : value(v), row(r), col(c) {}
};

struct MatrixItemComparator {
  bool operator()(const MatrixItem& a, const MatrixItem& b) {
    return a.value > b.value; // min heap
  }
};

int kthSmallestNumberInSortedMatrixWithHeap(vector<vector<int>>& matrix, int k) {
  int n = matrix[0].size();
  priority_queue<MatrixItem, vector<MatrixItem>, MatrixItemComparator> minHeap;
  // O(n log(n))
  for (int i = 0; i < n; i++) {
    if (!matrix[i].empty()) {
      minHeap.push(MatrixItem(matrix[i][0], i, 0));
    }
  }
  int count = 0;
  // O(k log(n)) pop()/push() will only happen for k times at most
  while (!minHeap.empty()) {
    MatrixItem item = minHeap.top();
    minHeap.pop();
    count++;
    if (count == k) {
      return item.value;
    }
    int nextCol = item.col + 1;
    if (nextCol < n) {
      minHeap.push(MatrixItem(matrix[item.row][nextCol], item.row, nextCol));
    }
  }
  return -1;
}

// Test
int main() {
  vector<vector<int>> matrix = {{2, 6, 8}, {3, 7, 10}, {5, 8, 11}};
  cout << kthSmallestNumberInSortedMatrixWithHeap(matrix, 5) << endl; // 7
  
  return 0;
}

