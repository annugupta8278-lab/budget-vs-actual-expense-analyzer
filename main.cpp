#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Structure to store expense details
struct Expense {
    string category;
    float budget;
    float actual;
};

// Function template to calculate total
template <class T>
T calculateTotal(T arr[], int n) {
    T sum = 0;

    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    return sum;
}

// Function template to find maximum
template <class T>
T findMaximum(T arr[], int n) {
    T maximum = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] > maximum) {
            maximum = arr[i];
        }
    }

    return maximum;
}

// Function template to calculate difference
template <class T>
T calculateDifference(T a, T b) {
    return a - b;
}

// Budget class
class Budget {
public:
    Expense e[100];
    int n;

    void input() {
        cout << "Enter number of categories: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "\nEnter category name: ";
            cin >> e[i].category;

            cout << "Enter planned budget: ";
            cin >> e[i].budget;

            cout << "Enter actual expense: ";
            cin >> e[i].actual;
        }
    }
};

// Analyzer class
class Analyzer {
public:
    void analyze(Expense e[], int n) {

        float budget[100], actual[100], over[100];

        for (int i = 0; i < n; i++) {
            budget[i] = e[i].budget;
            actual[i] = e[i].actual;

            float diff = calculateDifference(
                e[i].actual, e[i].budget
            );

            if (diff > 0)
                over[i] = diff;
            else
                over[i] = 0;
        }

        float totalBudget = calculateTotal(budget, n);
        float totalActual = calculateTotal(actual, n);
        float largest = findMaximum(over, n);

        cout << "\n========== BUDGET ANALYSIS ==========\n";

        cout << left
             << setw(18) << "Category"
             << setw(12) << "Budget"
             << setw(12) << "Actual"
             << setw(12) << "Difference"
             << "Status\n";

        cout << "----------------------------------------------------------\n";

        for (int i = 0; i < n; i++) {

            float diff = calculateDifference(
                e[i].actual, e[i].budget
            );

            cout << left
                 << setw(18) << e[i].category
                 << setw(12) << e[i].budget
                 << setw(12) << e[i].actual
                 << setw(12) << diff;

            if (diff > 0) {
                float percent = 0;

                if (e[i].budget > 0)
                    percent = (diff / e[i].budget) * 100;

                cout << "Overspent (" << fixed
                     << setprecision(2) << percent << "%)";
            }
            else if (diff < 0) {
                float percent = 0;

                if (e[i].budget > 0)
                    percent = (diff / e[i].budget) * 100;

                cout << "Under budget (" << percent << "%)";
            }
            else {
                cout << "Within budget";
            }

            cout << endl;
        }

        cout << "\n========== FINAL RESULT ==========\n";

        cout << "Total Budget: " << totalBudget << endl;
        cout << "Total Actual Spending: " << totalActual << endl;
        cout << "Largest Overspend: " << largest << endl;

        // Display category with largest overspend
        cout << "Category: ";

        if (largest == 0) {
            cout << "None";
        }
        else {
            for (int i = 0; i < n; i++) {
                if (over[i] == largest) {
                    cout << e[i].category;
                    break;
                }
            }
        }

        float difference =
            calculateDifference(totalActual, totalBudget);

        cout << "\nOverall Difference: " << difference << endl;

        if (totalBudget > 0) {
            float percent = (difference / totalBudget) * 100;
            cout << "Overall Variance: " << percent << "%";
        }

        cout << "\n\n========== OVERSPENT CATEGORIES ==========\n";

        bool found = false;

        for (int i = 0; i < n; i++) {
            if (over[i] > 0) {
                found = true;

                float percent = 0;

                if (e[i].budget > 0)
                    percent = (over[i] / e[i].budget) * 100;

                cout << e[i].category
                     << " - " << over[i]
                     << " (" << percent << "%)\n";
            }
        }

        if (!found)
            cout << "No overspending!\n";
    }
};

// Main function
int main() {

    Budget b;
    Analyzer a;

    cout << "====================================\n";
    cout << " BUDGET VS ACTUAL EXPENSE ANALYZER\n";
    cout << "====================================\n";

    b.input();
    a.analyze(b.e, b.n);

    cout << "\nAnalysis Completed!\n";

    return 0;
}

