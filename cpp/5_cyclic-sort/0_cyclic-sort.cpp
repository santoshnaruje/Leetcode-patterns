/**
 *
 * Problem:
 * Given an array containing all the number from 1 to n without any duplicates, write
 * a function to sort the array in-place in O(n) and without any extra space.
 *
 * Example 1:
 * Input: [3, 1, 5, 4, 2]
 * Output: [1, 2, 3, 4, 5]
 *
 * Example 2:
 * Input: [2, 6, 4, 3, 1, 5]
 * Output: [1, 2, 3, 4, 5, 6]
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param vector<int> nums
 * @return vector<int>
 */
#include <vector>
#include <iostream>

using namespace std;

void swap(vector<int>& array, int i, int j) {
  int temp = array[i];
  array[i] = array[j];
  array[j] = temp;
}

vector<int> cyclicSort(vector<int>& nums) {
  for (int i = 0; i < nums.size(); i++) {
    /**
     * If index i doesn't hold its correct number `i + 1`, swap it to its
     * correct index `number[i] - 1`, keep swapping until number `i + 1` is
     * swapped to index i.
     *
     * Each swap will guarantee that one number is being placed to its correct
     * position, so the sorting can be finished with O(n) time.
     */
    while (nums[i] != i + 1) {
      swap(nums, i, nums[i] - 1);
    }
  }
  return nums;
}

// Test
int main() {
  vector<int> arr1 = {3, 1, 5, 4, 2};
  vector<int> result1 = cyclicSort(arr1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [1, 2, 3, 4, 5]
  
  vector<int> arr2 = {2, 6, 4, 3, 1, 5};
  vector<int> result2 = cyclicSort(arr2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [1, 2, 3, 4, 5, 6]
  
  return 0;
}

