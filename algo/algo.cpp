#include <iostream>
#include <vector>
#include <string>

#include "Brute Force.h"
#include "Dynamic Programming.h"
#include "Divide & Conquer.h"
#include "TESTING.h"

using namespace std;


// =========================
// UI
// =========================

void printBanner() {

    cout << "\n=====================================\n";
    cout << " Longest Increasing Subsequence\n";
    cout << "=====================================\n";
    cout << "LIS must contain at least 3 elements\n";
}

void printMenu() {

    cout << "\n";
    cout << "1. Brute Force\n";
    cout << "2. Dynamic Programming\n";
    cout << "3. Divide & Conquer\n";
    cout << "4. Compare All Methods\n";
    cout << "5. Run Test Cases\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

void printSeq(const vector<double>& v) {

    cout << "[";

    for (int i = 0; i < (int)v.size(); i++) {

        cout << v[i];

        if (i + 1 < (int)v.size())
            cout << ", ";
    }

    cout << "]";
}

void printAll(const vector<vector<double>>& all) {

    if (all.empty()) {

        cout << "No LIS found\n";
        return;
    }

    cout << "\nPossible LIS:\n";

    for (int i = 0; i < (int)all.size(); i++) {

        cout << i + 1 << ". ";

        printSeq(all[i]);

        cout << "\n";
    }
}

void printResult(const string& name, int len, const vector<double>& seq) {

    cout << "\nMethod: " << name << "\n";

    if (len < 3) {

        cout << "No LIS found\n";
        return;
    }

    cout << "MAX LIS Length: " << len << "\n";
}


// =========================
// INPUT
// =========================

vector<double> getInput() {

    double n;  // Read as double

    cout << "Enter number of elements: ";

    if (!(cin >> n)) {

        cout << "Invalid input\n";

        cin.clear();
        cin.ignore(1000, '\n');

        return {};
    }

    int n_int = (int)floor(n);  

    if (n_int < 3) {

        cout << "Input must have at least 3 elements\n";

        return {};
    }

    vector<double> arr(n_int);  

    cout << "Enter elements: ";

    for (int i = 0; i < n_int; i++) {

        if (!(cin >> arr[i])) {

            cout << "Invalid input\n";

            cin.clear();
            cin.ignore(1000, '\n');

            return {};
        }
    }

    return arr;
}


// =========================
// MAIN
// =========================

int main() {

    BruteForce bf;
    DynamicProgramming dp;
    DivideConquer dc;
    TESTING tester;

    printBanner();

    int choice;

    do {

        printMenu();

        if (!(cin >> choice)) {

            cout << "Invalid input\n";

            cin.clear();
            cin.ignore(1000, '\n');

            continue;
        }

        if (choice < 0 || choice > 5) {

            cout << "Invalid choice\n";

            continue;
        }

        if (choice == 0) {

            cout << "Goodbye\n";

            break;
        }

        if (choice == 5) {

            tester.runAllTests();

            continue;
        }

        vector<double> arr = getInput();

        if (arr.empty()) {
            continue;
        }


        // =========================
        // BRUTE FORCE
        // =========================

        if (choice == 1) {

            vector<vector<double>> all;

            int len = bf.solveAll(arr, all);

            printResult("Brute Force", len, {});

            printAll(all);
        }


        // =========================
        // DYNAMIC PROGRAMMING
        // =========================

        else if (choice == 2) {

            vector<double> res;

            int len = dp.solve(arr, res);

            printResult("Dynamic Programming", len, res);

            if (len >= 3) {
                cout << "Sequence: ";
                printSeq(res);

                cout << "\n";
            }
        }


        // =========================
        // DIVIDE & CONQUER
        // =========================

        else if (choice == 3) {

            vector<vector<double>> all;

            int len = dc.solveAll(arr, all);

            printResult("Divide & Conquer", len, {});

            printAll(all);
        }


        // =========================
        // COMPARE ALL
        // =========================

        else if (choice == 4) {

            cout << "\n========== COMPARISON ==========\n";


            // Brute Force
            vector<vector<double>> a1;

            int l1 = bf.solveAll(arr, a1);

            printResult("Brute Force", l1, {});

            printAll(a1);


            // Dynamic Programming
            vector<double> r2;
            int l2 = dp.solve(arr, r2);
            printResult("Dynamic Programming", l2, r2);
            if (l2 >= 3) {
                cout << "Sequence: ";
                printSeq(r2);
                cout << "\n";
            }


            // Divide & Conquer
            vector<vector<double>> a3;

            int l3 = dc.solveAll(arr, a3);

            printResult("Divide & Conquer", l3, {});

            printAll(a3);
        }

    } while (choice != 0);

    return 0;
}