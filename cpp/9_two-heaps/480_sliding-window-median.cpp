/**
 *
 * Problem:
 * Given an array of numbers and a number k, find the median of all the k sized
 * sub-arrays (or windows) of the array.
 * https://leetcode.com/problems/sliding-window-median/
 *
 * Example 1:
 * Input: nums=[1, 2, -1, 3, 5], k = 2
 * Output: [1.5, 0.5, 1.0, 4.0]
 * Explanation: Lets consider all windows of size 2:
 *  [1, 2, -1, 3, 5] -> median is 1.5
 *  [1, 2, -1, 3, 5] -> median is 0.5
 *  [1, 2, -1, 3, 5] -> median is 1.0
 *  [1, 2, -1, 3, 5] -> median is 4.0
 *
 *
 * Example 2:
 * Input: nums=[1, 2, -1, 3, 5], k = 3
 * Output: [1.0, 2.0, 3.0]
 * Explanation: Lets consider all windows of size 3:
 *  [1, 2, -1, 3, 5] -> median is 1.0
 *  [1, 2, -1, 3, 5] -> median is 2.0
 *  [1, 2, -1, 3, 5] -> median is 3.0
 *
 *
 * Time: O(nk)
 * Space: O(k) <- 2 heaps
 *
 * @param vector<int> nums
 * @param int k
 * @return vector<double>
 */
#include <vector>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

void reBalanceHeaps(priority_queue<int>& smallerPart, priority_queue<int, vector<int>, greater<int>>& largerPart) {
  if (smallerPart.size() < largerPart.size()) {
    smallerPart.push(largerPart.top());
    largerPart.pop();
  } else if (smallerPart.size() > largerPart.size() + 1) {
    largerPart.push(smallerPart.top());
    smallerPart.pop();
  }
}

vector<double> medianOfSlidingWindow(vector<int>& nums, int k) {
  priority_queue<int> smallerPart; // max heap
  priority_queue<int, vector<int>, greater<int>> largerPart; // min heap
  unordered_map<int, int> removed; // track removed elements

  vector<double> result;
  for (int i = 0; i < nums.size(); i++) {
    // insert - O(log(k))
    if (smallerPart.empty() || nums[i] <= smallerPart.top()) {
      smallerPart.push(nums[i]);
    } else {
      largerPart.push(nums[i]);
    }

    // re-balance - O(log(k))
    reBalanceHeaps(smallerPart, largerPart);

    if (i >= k - 1) {
      // get median
      if (smallerPart.size() == largerPart.size()) {
        result.push_back((smallerPart.top() + largerPart.top()) / 2.0);
      } else {
        result.push_back(smallerPart.top());
      }

      // remove - O(k) removing item requires k
      int numToRemove = nums[i - k + 1];
      removed[numToRemove]++;
      
      // Clean up removed elements from heap tops
      while (!smallerPart.empty() && removed[smallerPart.top()] > 0) {
        removed[smallerPart.top()]--;
        smallerPart.pop();
      }
      while (!largerPart.empty() && removed[largerPart.top()] > 0) {
        removed[largerPart.top()]--;
        largerPart.pop();
      }
      
      // re-balance - O(log(k))
      reBalanceHeaps(smallerPart, largerPart);
    }
  }
  return result;
}

// Test
int main() {
  vector<int> nums1 = {1, 2, -1, 3, 5};
  vector<double> result1 = medianOfSlidingWindow(nums1, 2);
  for (double val : result1) {
    cout << val << " ";
  }
  cout << endl; // [1.5, 0.5, 1, 4]
  
  vector<int> nums2 = {1, 2, -1, 3, 5};
  vector<double> result2 = medianOfSlidingWindow(nums2, 3);
  for (double val : result2) {
    cout << val << " ";
  }
  cout << endl; // [1, 2, 3]
  
  return 0;
}

