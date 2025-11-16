/**
 *
 * Problem:
 * Given an array of numbers sorted in an ascending order, find the ceiling of a given
 * number 'key'. The ceiling of the 'key' will be the smallest element in the given array
 * greater than or equal to the 'key'. Write a function to return the index of the
 * ceiling of the 'key'. If there isn't any ceiling return -1.
 *
 * Example 1:
 * Input: [4, 6, 10], key = 6
 * Output: 1
 * Explanation: The smallest number greater than or equal to '6' is '6' having index '1'.
 *
 * Example 2:
 * Input: [1, 3, 8, 10, 15], key = 12
 * Output: 4
 * Explanation: The smallest number greater than or equal to '12' is '15' having index
 * '4'.
 *
 *
 * Time: O(log n)
 * Space: O(1)
 *
 * @param vector<int> arr
 * @param int key
 * @return int
 */
#include <vector>
#include <iostream>

using namespace std;

int ceilingOfNumber(vector<int>& arr, int key) {
  int start = 0;
  int end = arr.size();
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (arr[middle] >= key) {
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  if (start < arr.size()) {
    return start;
  }
  return -1;
}

// Test
int main() {
  vector<int> arr1 = {4, 6, 10};
  cout << ceilingOfNumber(arr1, 6) << endl; // 1
  
  vector<int> arr2 = {1, 3, 8, 10, 15};
  cout << ceilingOfNumber(arr2, 12) << endl; // 4
  
  vector<int> arr3 = {4, 6, 10};
  cout << ceilingOfNumber(arr3, 17) << endl; // -1
  
  vector<int> arr4 = {4, 6, 10};
  cout << ceilingOfNumber(arr4, -1) << endl; // 0
  
  return 0;
}

