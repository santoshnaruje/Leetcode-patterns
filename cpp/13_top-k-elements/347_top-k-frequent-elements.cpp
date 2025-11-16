/**
 *
 * Problem:
 * Given an unsorted array of numbers, find the top K frequently occurring numbers in
 * it.
 * https://leetcode.com/problems/top-k-frequent-elements/
 *
 * Example 1:
 * Input: [1, 3, 5, 12, 11, 12, 11], K = 2
 * Output: [12, 11]
 * Explanation: Both '11' and '12' appeared twice.
 *
 *
 * Example 2:
 * Input: [5, 12, 11, 3, 11], K = 2
 * Output: [11, 5] or [11, 12] or [11, 3]
 * Explanation: Only '11' appeared twice, all other numbers appeared once.
 *
 *
 * Time: O(n) + O(n log(k))
 * Space: O(n) <- for heap and `freqMap`
 *
 * @param vector<int> nums
 * @param int k
 * @return vector<int>
 */
#include <vector>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

vector<int> findTopKFrequentElements(vector<int>& nums, int k) {
  unordered_map<int, int> freqMap;
  for (int i = 0; i < nums.size(); i++) {
    freqMap[nums[i]]++;
  }
  /**
   * Similar as the problem 215_kth-largest-element-in-an-array, the difference here is
   * we need to store both the number and its frequency (comparison factor) in the heap.
   */
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap; // min heap by frequency
  for (auto& entry : freqMap) {
    if (minHeap.size() < k) {
      minHeap.push({entry.second, entry.first});
    } else if (entry.second > minHeap.top().first) {
      minHeap.pop();
      minHeap.push({entry.second, entry.first});
    }
  }
  vector<int> result;
  while (!minHeap.empty()) {
    result.push_back(minHeap.top().second);
    minHeap.pop();
  }
  return result;
}

// Test
int main() {
  vector<int> nums1 = {1, 3, 5, 12, 11, 12, 11};
  vector<int> result1 = findTopKFrequentElements(nums1, 2);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [11, 12]
  
  vector<int> nums2 = {5, 12, 11, 3, 11};
  vector<int> result2 = findTopKFrequentElements(nums2, 2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [5, 11]
  
  return 0;
}

