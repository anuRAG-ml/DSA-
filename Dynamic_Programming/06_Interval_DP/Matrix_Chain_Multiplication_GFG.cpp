/*
Problem: Matrix Chain Multiplication
Platform: GeeksforGeeks
Link: https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1

Pattern: Interval DP

Given dimensions arr[] where matrix i has dimensions
arr[i-1] x arr[i], find the minimum number of scalar
multiplications needed to multiply the full chain.

Transition:
dp[i][j] = min over k in [i, j-1] of
           dp[i][k] + dp[k+1][j] + arr[i-1]*arr[k]*arr[j]

Time:  O(N^3)
Space: O(N^2)

Note: Reconstructed C++ implementation for the standard GFG interface.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int matrixMultiplication(int N, int arr[]) {
        vector<vector<long long>> dp(N, vector<long long>(N, 0));

        for (int len = 2; len < N; ++len) {
            for (int i = 1; i + len - 1 < N; ++i) {
                int j = i + len - 1;
                dp[i][j] = LLONG_MAX;

                for (int k = i; k < j; ++k) {
                    long long cost = dp[i][k] + dp[k + 1][j]
                                   + 1LL * arr[i - 1] * arr[k] * arr[j];
                    dp[i][j] = min(dp[i][j], cost);
                }
            }
        }

        return static_cast<int>(dp[1][N - 1]);
    }
};
