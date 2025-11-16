/**
 *
 * Problem:
 * Given an array of points in the a 2D plane, find K closest points to the origin
 * (0, 0). Here, the distance between two points on a plane is the Euclidean distance.
 * https://leetcode.com/problems/k-closest-points-to-origin/
 *
 * Example 1:
 * Input: points = [[1,2],[1,3]], K = 1
 * Output: [[1,2]]
 * Explanation: The Euclidean distance between (1, 2) and the origin is sqrt(5). The
 * Euclidean distance between (1, 3) and the origin is sqrt(10). Since sqrt(5) < sqrt(10)
 * therefore (1, 2) is closer to the origin.
 *
 * Example 2:
 * Input: point = [[1, 3], [3, 4], [2, -1]], K = 2
 * Output: [[1, 3], [2, -1]]
 *
 *
 * Time: O(n log(k))
 * Space: O(k) <- for heap
 *
 * @param vector<vector<int>> points
 * @param int k
 * @return vector<vector<int>>
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

int getDistance(vector<int>& point) {
  return point[0] * point[0] + point[1] * point[1];
}

vector<vector<int>> findKClosestPointsToOrigin(vector<vector<int>>& points, int k) {
  /**
   * Similar as the problem 0_kth-smallest-element-in-an-array, the difference here
   * is we need to store the index in the heap together with the distance (comparison
   * factor).
   */
  priority_queue<pair<int, int>> maxHeap; // max heap by distance
  for (int i = 0; i < points.size(); i++) {
    int distance = getDistance(points[i]);
    if (i < k) {
      // item in heap: [ index, distance ]
      maxHeap.push({distance, i});
    } else if (distance < maxHeap.top().first) {
      maxHeap.pop();
      maxHeap.push({distance, i});
    }
  }
  vector<vector<int>> result;
  while (!maxHeap.empty()) {
    result.push_back(points[maxHeap.top().second]);
    maxHeap.pop();
  }
  return result;
}

// Test
int main() {
  vector<vector<int>> points1 = {{1, 2}, {1, 3}};
  vector<vector<int>> result1 = findKClosestPointsToOrigin(points1, 1);
  for (auto& point : result1) {
    cout << "[" << point[0] << "," << point[1] << "] ";
  }
  cout << endl; // [[1, 2]]
  
  vector<vector<int>> points2 = {{1, 3}, {3, 4}, {2, -1}};
  vector<vector<int>> result2 = findKClosestPointsToOrigin(points2, 2);
  for (auto& point : result2) {
    cout << "[" << point[0] << "," << point[1] << "] ";
  }
  cout << endl; // [[1, 3], [2, -1]]
  
  return 0;
}

