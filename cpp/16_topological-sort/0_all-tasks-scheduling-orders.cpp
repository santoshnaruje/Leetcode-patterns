/**
 *
 * Problem:
 * There are N tasks, labeled from 0 to N-1. Each task can have some prerequisite
 * tasks which need to be completed before it can be scheduled. Given the number of tasks
 * and a list of prerequisite pairs, write a method to print all possible ordering of
 * tasks meeting all prerequisites.
 *
 * Example 1:
 * Input: Tasks=3, Prerequisites=[0, 1], [1, 2]
 * Output: [0, 1, 2]
 * Explanation: There is only possible ordering of the tasks.
 *
 * Example 2:
 * Input: Tasks=6, Prerequisites=[2, 5], [0, 5], [0, 4], [1, 4], [3, 2], [1, 3]
 * Output: Multiple possible orderings (see JS file for full list)
 *
 *
 * Time: O(V! * E)
 * Space: O(V! * E) <- for result
 *
 * @param int tasks
 * @param vector<vector<int>> prerequisites
 * @return vector<vector<int>>
 */
#include <vector>
#include <iostream>

using namespace std;

void getOrderFromSources(vector<int>& sources, vector<vector<int>>& graph, 
                        vector<int>& inDegrees, vector<bool>& used,
                        vector<int>& currentResult, vector<vector<int>>& results) {
  // end condition
  if (currentResult.size() == inDegrees.size()) {
    results.push_back(currentResult);
    return;
  }
  /**
   * We have multiple choices in `sources`, we can start with any of them, so we
   * follow the strategy of the backtrack:
   *  1. do choice
   *  2. recursion
   *  3. revert choice
   */
  for (int i = 0; i < sources.size(); i++) {
    if (used[i]) {
      continue;
    }
    used[i] = true;
    // the same logic as we use in 0_topological-sort
    int task1 = sources[i];
    currentResult.push_back(task1);
    vector<int> newSources;
    for (int task2 : graph[task1]) {
      inDegrees[task2]--;
      if (inDegrees[task2] == 0) {
        newSources.push_back(task2);
      }
    }
    sources.insert(sources.end(), newSources.begin(), newSources.end());
    getOrderFromSources(sources, graph, inDegrees, used, currentResult, results);
    // revert all the logic (choices) above before next loop
    sources.erase(sources.end() - newSources.size(), sources.end());
    for (int task2 : graph[task1]) {
      inDegrees[task2]++;
    }
    currentResult.pop_back();
    used[i] = false;
  }
}

vector<vector<int>> findAllTasksSchedulingOrders(int tasks, vector<vector<int>>& prerequisites) {
  /**
   * Similar as the problem 0_topological-sort, the only difference is: instead of
   * returning the true/false of the scheduling tasks, here we need to return all
   * the possible orders. So basically when we have the `sources` in Step 2
   * (explained in README), we need to use backtrack strategy to loop through all
   * the possible task in the `sources`.
   */
  vector<int> inDegrees(tasks, 0);
  vector<vector<int>> graph(tasks);
  
  // O(V + E)
  for (int i = 0; i < prerequisites.size(); i++) {
    int task1 = prerequisites[i][0];
    int task2 = prerequisites[i][1];
    graph[task1].push_back(task2);
    inDegrees[task2]++;
  }
  
  // O(V)
  vector<int> sources;
  for (int i = 0; i < inDegrees.size(); i++) {
    if (inDegrees[i] == 0) {
      sources.push_back(i);
    }
  }
  
  vector<vector<int>> results;
  vector<bool> used(sources.size(), false);
  vector<int> currentResult;
  /**
   * O(V! * (V + E)) - if we don't consider all the orders, the time complexity will
   * be O(V + E) as we discussed in 0_topological-sort. Taking all possible orders
   * into consideration, if `sources` length is K, it can have K! permutations, for
   * each permutation, we need to run through all the logic in the recursion, and
   * the worse case that `sources` can contain `V` tasks.
   */
  getOrderFromSources(sources, graph, inDegrees, used, currentResult, results);
  return results;
}

// Test
int main() {
  vector<vector<int>> prerequisites1 = {{0, 1}, {1, 2}};
  vector<vector<int>> result1 = findAllTasksSchedulingOrders(3, prerequisites1);
  for (auto& order : result1) {
    for (int val : order) {
      cout << val << " ";
    }
    cout << endl;
  }
  // [[0, 1, 2]]
  
  return 0;
}

