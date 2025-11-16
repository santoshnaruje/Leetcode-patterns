/**
 *
 * Problem:
 * Design a class to efficiently find the Kth largest element in a stream of numbers.
 * The class should have the following two things:
 *  * The constructor of the class should accept an integer array containing initial
 * numbers from the stream and an integer K.
 *  * The class should expose a function add(int num) which will store the given number
 * and return the Kth largest number.
 * https://leetcode.com/problems/kth-largest-element-in-a-stream/
 *
 * Example 1:
 * Input: [3, 1, 5, 12, 2, 11], K = 4
 *  1. Calling add(6) should return '5'.
 *  2. Calling add(13) should return '6'.
 *  3. Calling add(4) should still return '6'.
 *
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

class KthLargestNumberInStream {
public:
  /**
   *
   * Time: O(n log(n))
   * Space: O(k)
   *
   * @param int k
   * @param vector<int> nums
   */
  KthLargestNumberInStream(int k, vector<int>& nums) {
    minHeap = priority_queue<int, vector<int>, greater<int>>();
    /**
     * Similar as problem 215_kth-largest-element-in-an-array, the difference here is
     * when we initialize the class here, `nums.size()` might be smaller than `k`,
     * that's why we store `k` on the instance cause it will be used in the below `add`
     * function.
     */
    this->k = k;
    for (int i = 0; i < nums.size(); i++) {
      if (i < k) {
        minHeap.push(nums[i]);
      } else if (nums[i] > minHeap.top()) {
        minHeap.pop();
        minHeap.push(nums[i]);
      }
    }
  }

  /**
   *
   * Time: O(log(k))
   *
   * @param int val
   * @return int
   */
  int add(int val) {
    /**
     * If the heap size is smaller than `k`, it will fall in the above `i < k` condition,
     * so we need to push it into the heap anyway. The other logic is the same as the
     * logic above in the `constructor()` because heap already has `k` size.
     */
    if (minHeap.size() < k) {
      minHeap.push(val);
    } else if (val > minHeap.top()) {
      minHeap.pop();
      minHeap.push(val);
    }
    return minHeap.top();
  }

private:
  priority_queue<int, vector<int>, greater<int>> minHeap; // min heap
  int k;
};

// Test
int main() {
  vector<int> nums = {3, 1, 5, 12, 2, 11};
  KthLargestNumberInStream kthLargestNumber(4, nums);
  cout << kthLargestNumber.add(6) << endl; // 5
  cout << kthLargestNumber.add(13) << endl; // 6
  cout << kthLargestNumber.add(4) << endl; // 6
  
  return 0;
}

