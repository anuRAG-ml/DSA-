/*
Problem: 1547. Minimum Cost to Cut a Stick
Platform: LeetCode
Link: https://leetcode.com/problems/minimum-cost-to-cut-a-stick/

Pattern: Interval DP

Choose the first cut k inside an interval (left, right).
The current cut costs right-left, then the two resulting
sub-intervals are solved independently.

After sorting cuts and adding boundaries 0 and n:
dp[i][j] = min over k in (i, j) of
           (points[j] - points[i]) + dp[i][k] + dp[k][j]

Time:  O(C^3), where C is the number of cuts
Space: O(C^2)

Note: Reconstructed C++ implementation based on the problem discussed.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        vector<int> points = cuts;
        points.push_back(0);
        points.push_back(n);
        sort(points.begin(), points.end());

        int m = static_cast<int>(points.size());
        vector<vector<int>> dp(m, vector<int>(m, 0));

        for (int len = 2; len < m; ++len) {
            for (int i = 0; i + len < m; ++i) {
                int j = i + len;
                dp[i][j] = INT_MAX;

                for (int k = i + 1; k < j; ++k) {
                    dp[i][j] = min(
                        dp[i][j],
                        points[j] - points[i] + dp[i][k] + dp[k][j]
                    );
                }
            }
        }

        return dp[0][m - 1];
    }
};
