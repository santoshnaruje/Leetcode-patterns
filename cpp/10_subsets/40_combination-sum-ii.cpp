/**
 *
 * Problem:
 * Given a collection of candidate numbers (`candidates`) and a target number
 * (`target`), find all unique combinations in `candidates` where the candidate numbers
 * sum to `target`. Each number in `candidates` may only be used once in the combination.
 * Note: The solution set must not contain duplicate combinations.
 * https://leetcode.com/problems/combination-sum-ii/
 *
 * Example 1:
 * Input: candidates = [10,1,2,7,6,1,5], target = 8
 * Output:
 * [
 *   [1,1,6],
 *   [1,2,5],
 *   [1,7],
 *   [2,6]
 * ]
 *
 * Example 2:
 * Input: candidates = [2,5,2,1,2], target = 5
 * Output:
 * [
 *   [1,2,2],
 *   [5]
 * ]
 *
 *
 * Time: O(n 2^n)
 * Space: O(2^n) <- result
 *
 * @param vector<int> candidates
 * @param int target
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

void backtrack(
  vector<int>& candidates,
  int target,
  int currentIndex,
  vector<int>& currentArr,
  vector<vector<int>>& combinations
) {
  /**
   * Similar to the problem 90_subsets-ii, the only difference here is for all
   * the combinations we need to check their sum against this `target`, only
   * push it to the final result when the sum is equal to `target`.
   */
  if (target == 0) {
    // O(n) to copy an array
    combinations.push_back(currentArr);
    return;
  }
  if (target < 0) {
    return;
  }
  for (int i = currentIndex; i < candidates.size(); i++) {
    if (i > currentIndex && candidates[i] == candidates[i - 1]) {
      continue;
    }
    currentArr.push_back(candidates[i]);
    backtrack(
      candidates,
      target - candidates[i],
      i + 1,
      currentArr,
      combinations
    );
    currentArr.pop_back();
  }
}

vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
  // O(n * log(n))
  sort(candidates.begin(), candidates.end());
  vector<vector<int>> combinations;
  vector<int> currentArr;
  backtrack(candidates, target, 0, currentArr, combinations);
  return combinations;
}

// Test
int main() {
  vector<int> candidates1 = {10, 1, 2, 7, 6, 1, 5};
  vector<vector<int>> result1 = combinationSum2(candidates1, 8);
  for (auto& comb : result1) {
    cout << "[";
    for (int i = 0; i < comb.size(); i++) {
      cout << comb[i];
      if (i < comb.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl;
  // [ [1,1,6], [1,2,5], [1,7], [2,6] ]
  
  vector<int> candidates2 = {2, 5, 2, 1, 2};
  vector<vector<int>> result2 = combinationSum2(candidates2, 5);
  for (auto& comb : result2) {
    cout << "[";
    for (int i = 0; i < comb.size(); i++) {
      cout << comb[i];
      if (i < comb.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl;
  // [ [1,2,2], [5] ]
  
  return 0;
}

