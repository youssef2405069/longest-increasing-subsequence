#ifndef BRUTE_FORCE_H
#define BRUTE_FORCE_H

#include <iostream>
#include <vector>
using namespace std;

class BruteForce {
private:
	int maxLen;
	vector<vector<double>> allLIS;

	// Check if a subsequence is strictly increasing
	bool isIncreasing(vector<double>& sub) {
		for (int i = 1; i < (int)sub.size(); i++) {
			if (sub[i] <= sub[i - 1])
				return false;
		}
		return true;
	}

	// Recursively generate all subsequences
	void generate(vector<double>& arr, int index, vector<double>& sub) {
		if (index == (int)arr.size()) {
			// Only keep strictly increasing subsequences of length >= 3
			if ((int)sub.size() >= 3 && isIncreasing(sub)) {
				if ((int)sub.size() > maxLen) {
					maxLen = (int)sub.size();
					allLIS.clear();
					allLIS.push_back(sub);
				}
				else if ((int)sub.size() == maxLen) {
					allLIS.push_back(sub);
				}
			}
			return;
		}
		sub.push_back(arr[index]);
		generate(arr, index + 1, sub);
		sub.pop_back();
		generate(arr, index + 1, sub);
	}

public:
	

	// Returns max LIS length and ALL possible sequences (condition 2)
	int solveAll(vector<double> arr, vector<vector<double>>& result) {
		maxLen = 0;
		allLIS.clear();
		vector<double> sub;
		generate(arr, 0, sub);
		result = allLIS;
		return maxLen;
	}
};

#endif
