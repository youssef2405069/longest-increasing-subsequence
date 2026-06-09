#ifndef DYNAMIC_PROGRAMMING_H
#define DYNAMIC_PROGRAMMING_H

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class DynamicProgramming {
public:
    // Returns max LIS length and reconstructs ONE optimal sequence
    int solve(vector<double> arr, vector<double>& result) {
        int n = (int)arr.size();
        if (n == 0) return 0;

        vector<int> dp(n, 1);       // dp[i] = LIS length ending at index i
        vector<int> parent(n, -1);  // to reconstruct the sequence
        int maxLength = 1;
        int lastIndex = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[i] > arr[j] && dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    parent[i] = j;
                }
            }
            if (dp[i] > maxLength) {
                maxLength = dp[i];
                lastIndex = i;
            }
        }

        // Reconstruct sequence
        result.clear();
        while (lastIndex != -1) {
            result.push_back(arr[lastIndex]);
            lastIndex = parent[lastIndex];
        }
        reverse(result.begin(), result.end());

        // If the best LIS is less than 3, clear result (condition 1)
        if (maxLength < 3) {
            result.clear();
            return 0;
        }

        return maxLength;
    }
};

#endif
