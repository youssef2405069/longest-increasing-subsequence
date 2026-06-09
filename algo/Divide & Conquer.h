#ifndef DIVIDE_CONQUER_H
#define DIVIDE_CONQUER_H

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class DivideConquer {
private:
    template<typename T>
    bool isIncreasing(const vector<T>& seq) {
        for (int i = 1; i < (int)seq.size(); i++) {
            if (seq[i] <= seq[i - 1])
                return false;
        }
        return true;
    }

    template<typename T>
    vector<vector<T>> merge(const vector<vector<T>>& left,
        const vector<vector<T>>& right) {
        vector<vector<T>> result;
        for (int i = 0; i < (int)left.size(); i++)
            result.push_back(left[i]);

        for (int i = 0; i < (int)right.size(); i++)
            result.push_back(right[i]);

        for (int i = 0; i < (int)left.size(); i++) {
            for (int j = 0; j < (int)right.size(); j++) {
                vector<T> merged = left[i];
                for (int k = 0; k < (int)right[j].size(); k++)
                    merged.push_back(right[j][k]);
                if (isIncreasing(merged))
                    result.push_back(merged);
            }
        }
        return result;
    }

    template<typename T>
    vector<vector<T>> divideSolve(T arr[], int left, int right) {
        if (left == right)
            return { { arr[left] } };
        int mid = (left + right) / 2;
        vector<vector<T>> L = divideSolve(arr, left, mid);
        vector<vector<T>> R = divideSolve(arr, mid + 1, right);
        return merge(L, R);
    }

    // Shared internal solver used by both solve() and solveAll()
    int internalSolve(vector<double> arr, vector<vector<double>>& allResult) {
        if (arr.empty()) return 0;
        vector<vector<double>> all =
            divideSolve<double>(arr.data(), 0, (int)arr.size() - 1);

        int maxLen = 0;
        for (int i = 0; i < (int)all.size(); i++)
            if (isIncreasing(all[i]))
                maxLen = max(maxLen, (int)all[i].size());

        // Only keep max-length increasing sequences (condition 2)
        for (int i = 0; i < (int)all.size(); i++) {

            if (isIncreasing(all[i]) &&
                (int)all[i].size() == maxLen &&
                (int)all[i].size() >= 3) {

                bool exists = false;

                for (int j = 0; j < (int)allResult.size(); j++) {

                    if (allResult[j] == all[i]) {

                        exists = true;
                        break;
                    }
                }

                if (!exists)
                    allResult.push_back(all[i]);
            }
        }


        if (maxLen < 3) {

            allResult.clear();
            return 0;
        }

        return maxLen;
    }
public:
    
    

    
    int solveAll(vector<double> arr, vector<vector<double>>& result) {
        return internalSolve(arr, result);
    }
};

#endif
