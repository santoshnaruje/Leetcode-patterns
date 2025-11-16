/**
 *
 * Problem:
 * Given two sorted arrays in ascending order, find K pairs with the smallest sum where
 * each pair consists of numbers from both the arrays.
 * https://leetcode.com/problems/find-k-pairs-with-smallest-sums/
 *
 * Example 1:
 * Input: nums1 = [1,7,11], nums2 = [2,4,6], k = 3
 * Output: [[1,2],[1,4],[1,6]]
 * Explanation: The first 3 pairs are returned from the sequence:
 * [1,2],[1,4],[1,6],[7,2],[7,4],[11,2],[7,6],[11,4],[11,6]
 *
 * Example 2:
 * Input: nums1 = [1,1,2], nums2 = [1,2,3], k = 2
 * Output: [1,1],[1,1]
 * Explanation: The first 2 pairs are returned from the sequence:
 * [1,1],[1,1],[1,2],[2,1],[1,2],[2,2],[1,3],[1,3],[2,3]
 *
 *
 * Time: O(k log(k))
 * Space: O(k) <- for heap
 *
 * @param vector<int> nums1
 * @param vector<int> nums2
 * @param int k
 * @return vector<vector<int>>
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

struct PairItem {
  int num1;
  int num2;
  int index2;
  PairItem(int n1, int n2, int i2) : num1(n1), num2(n2), index2(i2) {}
};

struct PairComparator {
  bool operator()(const PairItem& a, const PairItem& b) {
    return (a.num1 + a.num2) > (b.num1 + b.num2); // min heap by sum
  }
};

vector<vector<int>> findKPairsWithSmallestSums2(vector<int>& nums1, vector<int>& nums2, int k) {
  if (nums1.empty() || nums2.empty()) {
    return {};
  }
  // item in heap [number1 (from `nums1`), number2 (from nums2), index for number2]
  priority_queue<PairItem, vector<PairItem>, PairComparator> minHeap;
  int length1 = min((int)nums1.size(), k);
  // O(k log(k))
  for (int i = 0; i < length1; i++) {
    minHeap.push(PairItem(nums1[i], nums2[0], 0));
  }
  vector<vector<int>> results;
  // O(k log(k))
  while (!minHeap.empty() && results.size() < k) {
    PairItem item = minHeap.top();
    minHeap.pop();
    results.push_back({item.num1, item.num2});
    /**
     * 3rd position of the item is like the linked list pointer, we need to store
     * that in the heap to know what the next number in `nums2` to choose.
     */
    int nextNumber2Index = item.index2 + 1;
    if (nextNumber2Index < nums2.size()) {
      minHeap.push(PairItem(item.num1, nums2[nextNumber2Index], nextNumber2Index));
    }
  }
  return results;
}

// Test
int main() {
  vector<int> nums1 = {1, 7, 11};
  vector<int> nums2 = {2, 4, 6};
  vector<vector<int>> result1 = findKPairsWithSmallestSums2(nums1, nums2, 3);
  for (auto& pair : result1) {
    cout << "[" << pair[0] << "," << pair[1] << "] ";
  }
  cout << endl; // [1,2], [1,4], [1,6]
  
  return 0;
}

