/*
Problem: 1947. Maximum Compatibility Score Sum
Platform: LeetCode
Link: https://leetcode.com/problems/maximum-compatibility-score-sum/

Pattern: Bitmask DP / Assignment DP

Assign one unique student to each mentor.
A bit in mask indicates whether that student has already
been assigned. dp[mask] stores the best score after
assigning popcount(mask) mentors.

Time:  O(m * 2^m * n)
Space: O(2^m)
where m is the number of students/mentors and n is the
number of questions.

Note: Reconstructed C++ implementation based on the problem
previously discussed; not copied from the original submission.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxCompatibilitySum(vector<vector<int>>& students,
                            vector<vector<int>>& mentors) {
        int m = static_cast<int>(students.size());
        int n = static_cast<int>(students[0].size());

        vector<vector<int>> score(m, vector<int>(m, 0));

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m; ++j) {
                for (int q = 0; q < n; ++q) {
                    if (students[i][q] == mentors[j][q]) {
                        ++score[i][j];
                    }
                }
            }
        }

        int totalMasks = 1 << m;
        const int NEG_INF = -1000000000;
        vector<int> dp(totalMasks, NEG_INF);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            int mentorIndex = __builtin_popcount(
                static_cast<unsigned int>(mask)
            );

            if (mentorIndex == m || dp[mask] == NEG_INF) continue;

            for (int student = 0; student < m; ++student) {
                if (mask & (1 << student)) continue;

                int newMask = mask | (1 << student);
                dp[newMask] = max(
                    dp[newMask],
                    dp[mask] + score[student][mentorIndex]
                );
            }
        }

        return dp[totalMasks - 1];
    }
};
