/**
 *
 * Problem:
 * Given an array of intervals representing 'N' appointments, find out if a person
 * can attend all the appointments.
 *
 * Example 1:
 * Appointments: [[1,4], [2,5], [7,9]]
 * Output: false
 * Explanation: Since [1,4] and [2,5] overlap, a person cannot attend both of these
 * appointments.
 *
 * Example 2:
 * Appointments: [[6,7], [2,4], [8,12]]
 * Output: true
 * Explanation: None of the appointments overlap, therefore a person can attend all
 * of them.
 *
 * Time: O(nlog(n))
 * Space: O(n) <- sorting
 *
 * @param vector<vector<int>> appointments
 * @return bool
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

bool canAttendAllAppointments(vector<vector<int>>& appointments) {
  // O(nlog(n))
  sort(appointments.begin(), appointments.end(), [](const vector<int>& a, const vector<int>& b) {
    return a[0] < b[0];
  });
  // O(n)
  for (int i = 1; i < appointments.size(); i++) {
    /**
     * After sorting by start, it's guaranteed that current start is equal or greater
     * than the previous start, if the current start is less than the previous end,
     * which means the current interval overlaps with the previous interval.
     */
    if (appointments[i][0] < appointments[i - 1][1]) {
      return false;
    }
  }
  return true;
}

// Test
int main() {
  vector<vector<int>> appointments1 = {{1, 4}, {2, 5}, {7, 9}};
  cout << (canAttendAllAppointments(appointments1) ? "true" : "false") << endl; // false
  
  vector<vector<int>> appointments2 = {{6, 7}, {2, 4}, {8, 12}};
  cout << (canAttendAllAppointments(appointments2) ? "true" : "false") << endl; // true
  
  return 0;
}

