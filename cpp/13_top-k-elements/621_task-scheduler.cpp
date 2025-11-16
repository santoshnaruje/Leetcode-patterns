/**
 *
 * Problem:
 * You are given a list of tasks that need to be run, in any order, on a server. Each task
 * will take one CPU interval to execute but once a task has finished, it has a cooling
 * period during which it can't be run again. If the cooling period for all tasks is K
 * intervals, find the minimum number of CPU intervals that the server needs to finish all
 * tasks. If at any time the server can't execute any task then it must stay idle.
 * https://leetcode.com/problems/task-scheduler
 *
 * Example 1:
 * Input: [a, a, a, b, c, c], K=2
 * Output: 7
 * Explanation: a -> c -> b -> a -> c -> idle -> a
 *
 * Example 2:
 * Input: [a, b, a], K=3
 * Output: 5
 * Explanation: a -> b -> idle -> idle -> a
 *
 *
 * Time: O(n log(n))
 * Space: O(n)
 *
 * @param vector<string> tasks
 * @param int k
 * @return int
 */
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

int scheduleTasks(vector<string>& tasks, int k) {
  string idle = "idle";

  unordered_map<string, int> freqMap;
  // O(n)
  for (string task : tasks) {
    freqMap[task]++;
  }
  
  auto cmp = [&freqMap](string a, string b) {
    return freqMap[a] < freqMap[b]; // max heap by frequency
  };
  priority_queue<string, vector<string>, decltype(cmp)> maxHeap(cmp);
  // O(m log(m)) m: unique task count
  for (auto& entry : freqMap) {
    maxHeap.push(entry.first);
  }

  vector<string> resultArr;
  vector<string> preTasks;
  // O(n log(m)) every task being pushed once and popped once
  while (!maxHeap.empty() || !preTasks.empty()) {
    /**
     * Similar as problem 358_rearrange-string-k-distance-apart, the difference
     * here is we still need to make the loop go on even the heap is empty, as
     * long as we still have unhandled tasks in the `preTasks`.
     */
    if (!maxHeap.empty()) {
      string task = maxHeap.top();
      maxHeap.pop();
      freqMap[task]--;
      if (freqMap[task] == 0) {
        freqMap.erase(task);
      }
      resultArr.push_back(task);
      preTasks.push_back(task);
    } else {
      /**
       * Heap is empty and can't go on, what we do is just to push "idle" to
       * both the `resultArr` and `preTasks`, to treat this loop's popped task
       * is "idle". Why? We need to fill up the `preTasks` array to make sure it
       * meets the condition below `.length() == k + 1`, so it can `shift()` the
       * unhandled task and push it back to heap for processing.
       */
      resultArr.push_back(idle);
      preTasks.push_back(idle);
    }
    /**
     * We need this check here to stop the loop, otherwise it will keep adding
     * "idle" to the `preTasks` array above and the loop never stops.
     */
    if (freqMap.empty()) {
      break;
    }

    /**
     * Note: k = 3 means the same task should be separate by 3 other tasks in the middle.
     * For example, `preTasks = [a, b, c]` and `resultArr = [a, b, c]`, if we push "a" back
     * to the heap at this moment, "a" might be popped at next loop, so result array will
     * be `[a, b, c, a]`, which is not correct. That's why we put the `k + 1` check below.
     */
    if (preTasks.size() == k + 1) {
      string preTask = preTasks[0];
      preTasks.erase(preTasks.begin());
      if (preTask != idle && freqMap[preTask] > 0) {
        maxHeap.push(preTask);
      }
    }
  }
  return resultArr.size();
}

// Test
int main() {
  vector<string> tasks1 = {"a", "a", "a", "b", "c", "c"};
  cout << scheduleTasks(tasks1, 2) << endl; // 7
  
  vector<string> tasks2 = {"a", "b", "a"};
  cout << scheduleTasks(tasks2, 3) << endl; // 5
  
  return 0;
}

