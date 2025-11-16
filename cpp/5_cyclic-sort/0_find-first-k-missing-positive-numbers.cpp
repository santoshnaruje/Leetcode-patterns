/**
 *
 * Problem:
 * Given an unsorted array containing numbers and a number 'k', find the first 'k'
 * missing positive numbers in the array.
 *
 * Example 1:
 * Input: [3, -1, 4, 5, 5], k=3
 * Output: [1, 2, 6]
 * Explanation: The smallest missing positive numbers are 1, 2 and 6.
 *
 * Example 2:
 * Input: [2, 3, 4], k=3
 * Output: [1, 5, 6]
 * Explanation: The smallest missing positive numbers are 1, 5 and 6.
 *
 * Time: O(n + k)
 * Space: O(k) <- Set
 *
 * @param vector<int> nums
 * @param int k
 * @return vector<int>
 */
#include <vector>
#include <unordered_set>
#include <iostream>

using namespace std;

void swap(vector<int>& array, int i, int j) {
  int temp = array[i];
  array[i] = array[j];
  array[j] = temp;
}

vector<int> findFirstKMissingPositiveNumbers(vector<int>& nums, int k) {
  int n = nums.size();
  // Similar as 41_first-smallest-missing-positive for this part
  for (int i = 0; i < n; i++) {
    while (nums[i] != i + 1) {
      if (nums[i] >= 1 && nums[i] <= n && nums[i] != nums[nums[i] - 1]) {
        swap(nums, i, nums[i] - 1);
      } else {
        break;
      }
    }
  }
  vector<int> result;
  /**
   * We need `extraNumbers` to store the "invalid" numbers in the array because
   * these invalid numbers can be the missing positives. Also note here we only
   * push to the `result` when the length is less than k.
   */
  unordered_set<int> extraNumbers;
  for (int i = 0; i < nums.size(); i++) {
    if (result.size() < k) {
      if (nums[i] != i + 1) {
        extraNumbers.insert(nums[i]);
        result.push_back(i + 1);
      }
    } else {
      // if `result` already has k items, we are good to go, return it directly
      return result;
    }
  }
  /**
   * If the result length is still less than k, the missing positive will be
   * [n + 1, ...], we start with n+1 and check if the missing number is already
   * inside the `extraNumbers`, if so, we skip it.
   *
   * Time: O(k) because the length of `extraNumbers` and `result` are the same
   * according to line 50-51 above, the nested loop below can only run
   * `k - result.length` (outer while) + `extraNumber.size` (inner while),
   * which is exactly k times.
   */
  int nextMissingNumber = n + 1;
  while (result.size() < k) {
    while (extraNumbers.find(nextMissingNumber) != extraNumbers.end()) {
      nextMissingNumber++;
    }
    result.push_back(nextMissingNumber);
    nextMissingNumber++;
  }
  return result;
}

// Test
int main() {
  vector<int> arr1 = {3, -1, 4, 5, 5};
  vector<int> result1 = findFirstKMissingPositiveNumbers(arr1, 3);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [1, 2, 6]
  
  vector<int> arr2 = {2, 3, 4};
  vector<int> result2 = findFirstKMissingPositiveNumbers(arr2, 3);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [1, 5, 6]
  
  return 0;
}

