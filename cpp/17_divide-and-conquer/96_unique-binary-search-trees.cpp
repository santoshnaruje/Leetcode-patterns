/**
 *
 * Problem:
 * Given a number n, write a function to return the count of structurally unique Binary
 * Search Trees (BST) that can store values 1 to n.
 *
 * Example 1:
 * Input: 2
 * Output: 2
 * Explanation: As we saw in the previous problem, there are 2 unique BSTs storing
 * numbers from 1 to 2.
 *
 * Example 2:
 * Input: 3
 * Output: 5
 * Explanation: There will be 5 unique BSTs that can store numbers from 1 to 3.
 *
 *
 * Time: O(n^2) with memoization
 * Space: O(n^2)
 *
 * @param int n
 * @return int
 */
#include <vector>
#include <iostream>
#include <unordered_map>

using namespace std;

int countUniqueBSTBetween(int start, int end, unordered_map<string, int>& memo) {
  string cacheKey = to_string(start) + "," + to_string(end);
  if (memo.find(cacheKey) != memo.end()) {
    return memo[cacheKey];
  }
  
  if (start >= end) {
    return 1;
  }
  
  int count = 0;
  for (int rootValue = start; rootValue <= end; rootValue++) {
    int leftSubTreeRootsCount = countUniqueBSTBetween(start, rootValue - 1, memo);
    int rightSubTreeRootsCount = countUniqueBSTBetween(rootValue + 1, end, memo);
    count += leftSubTreeRootsCount * rightSubTreeRootsCount;
  }
  memo[cacheKey] = count;
  return count;
}

int countUniqueBST(int n) {
  unordered_map<string, int> memo;
  return countUniqueBSTBetween(1, n, memo);
}

/**
 * A non-recursive version.
 * Time: O(n^2)
 */
int countUniqueBST3(int n) {
  vector<int> results(n + 1, 0);
  results[0] = 1;
  
  /**
   * Think about the implementation: when i goes from 1~n,
   * we have F(n) = F(0) * F(n - 1) + F(1) * F(n - 2) + ... + F(n - 1) * F(0).
   */
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= i; j++) {
      results[i] += results[j - 1] * results[i - j];
    }
  }
  return results[n];
}

// Test
int main() {
  cout << countUniqueBST(2) << endl; // 2
  cout << countUniqueBST(3) << endl; // 5
  cout << countUniqueBST3(3) << endl; // 5
  
  return 0;
}

