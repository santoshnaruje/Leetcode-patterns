/**
 *
 * Problem:
 * Given two integer arrays to represent weights and profits of N items, we need to find
 * a subset of these items which will give us maximum profit such that their cumulative
 * weight is not more than a given number C. Each item can only be selected once, which
 * means either we put an item in the knapsack or we skip it.
 *
 * Items: { Apple, Orange, Banana, Melon }
 * Weights: { 2, 3, 1, 4 }
 * Profits: { 4, 5, 3, 7 }
 * Knapsack capacity: 5
 *
 * Apple + Orange (total weight 5) => 9 profit
 * Apple + Banana (total weight 3) => 7 profit
 * Orange + Banana (total weight 4) => 8 profit
 * Banana + Melon (total weight 5) => 10 profit  -> highest profit
 *
 */
#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

/**
 *
 * Solution 3: bottom-up dynamic programming.
 *
 * Time: O(n * capacity)
 * Space: O(n * capacity) <- for `dp`
 *
 * @param vector<int> weights
 * @param vector<int> profits
 * @param int capacity
 * @return int
 */
int knapsack3(vector<int>& weights, vector<int>& profits, int capacity) {
  int n = weights.size();
  vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));
  
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= capacity; j++) {
      if (j >= weights[i - 1]) {
        dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - weights[i - 1]] + profits[i - 1]);
      } else {
        dp[i][j] = dp[i - 1][j];
      }
    }
  }
  return dp[n][capacity];
}

/**
 *
 * Solution 4: bottom-up dynamic programming with reduced space.
 *
 * Time: O(n * capacity)
 * Space: O(capacity) <- for `dp`
 *
 * @param vector<int> weights
 * @param vector<int> profits
 * @param int capacity
 * @return int
 */
int knapsack4(vector<int>& weights, vector<int>& profits, int capacity) {
  int n = weights.size();
  vector<int> dp(capacity + 1, 0);
  
  for (int i = 1; i <= n; i++) {
    for (int j = capacity; j >= weights[i - 1]; j--) {
      dp[j] = max(dp[j], dp[j - weights[i - 1]] + profits[i - 1]);
    }
  }
  return dp[capacity];
}

// Test
int main() {
  vector<int> weights = {2, 3, 1, 4};
  vector<int> profits = {4, 5, 3, 7};
  cout << knapsack3(weights, profits, 5) << endl; // 10
  cout << knapsack4(weights, profits, 5) << endl; // 10
  
  return 0;
}

