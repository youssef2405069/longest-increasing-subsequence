#ifndef TESTING_H
#define TESTING_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

#include "Brute Force.h"
#include "Dynamic Programming.h"
#include "Divide & Conquer.h"

using namespace std;

class TESTING {

private:

    void printSeq(const vector<double>& seq) {

        cout << "[";

        for (int i = 0; i < (int)seq.size(); i++) {

            cout << seq[i];

            if (i + 1 < (int)seq.size())
                cout << ", ";
        }

        cout << "]";
    }


    void printAllSeq(const vector<vector<double>>& seqs) {

        if (seqs.empty()) {
            cout << "No LIS found\n";
            return;
        }

        for (int i = 0; i < (int)seqs.size(); i++) {

            cout << "Sequence " << i + 1 << ": ";

            printSeq(seqs[i]);

            cout << "\n";
        }
    }


    void runOne(const string& name, vector<double> arr, int expected) {

        cout << "\nTest: " << name << "\n";

        cout << "Input: ";
        printSeq(arr);
        cout << "\n";

        cout << "Expected LIS Length: " << expected << "\n";

        // CONDITION 1 (before run)
        if ((int)arr.size() < 3) {

            cout << "Blocked: array size < 3\n";

            cout << "Result: "
                << (expected < 3 ? "PASSED (blocked)" : "FAILED")
                << "\n";

            return;
        }

        BruteForce bf;
        DynamicProgramming dp;
        DivideConquer dc;

        vector<double> dpOne;
        vector<vector<double>> bfAll, dcAll;

        int bfLen = bf.solveAll(arr, bfAll);
        bf.solveAll(arr, bfAll);

        int dpLen = dp.solve(arr, dpOne);

        int dcLen = dc.solveAll(arr, dcAll);
        dc.solveAll(arr, dcAll);

        // CONDITION 1 (after run)
        if (bfLen < 3) {

            cout << "Blocked: LIS < 3\n";

            cout << "Result: "
                << (expected < 3 ? "PASSED (blocked)" : "FAILED")
                << "\n";

            return;
        }

        cout << "Max LIS Length: " << bfLen << "\n";

        cout << "\nBrute Force ALL LIS:\n";
        printAllSeq(bfAll);

        cout << "\nDynamic Programming ONE LIS:\n";
        cout << "Length: " << dpLen << " Sequence: ";
        printSeq(dpOne);
        cout << "\n";

        cout << "\nDivide & Conquer ALL LIS:\n";
        printAllSeq(dcAll);

        cout << "\nLengths BF: " << bfLen
            << " DP: " << dpLen
            << " DC: " << dcLen << "\n";

        bool pass = (bfLen == expected &&
            dpLen == expected &&
            dcLen == expected);

        cout << "Result: " << (pass ? "PASSED" : "FAILED") << "\n";
    }

public:

    void runAllTests() {

        cout << "Running Tests\n";

        runOne("Sorted Ascending", { 1,2,3,4,5 }, 5);

        runOne("Sorted Descending", { 5,4,3,2,1 }, 1);

        runOne("Random Mixed", { 10,9,2,5,3,7,101,18 }, 4);

        runOne("All Duplicates", { 3,3,3,3 }, 1);

        runOne("Single Element", { 42 }, 1);

        runOne("Empty Array", {}, 0);

        runOne("Classic Example", { 3,10,2,1,20 }, 3);

        runOne("Multiple LIS", { 1,3,2,4,5 }, 4);

        runOne("Two Elements", { 1,2 }, 1);

        runOne("Length 3", { 1,2,3 }, 3);

        cout << "Tests Finished\n";
    }
};

#endif
