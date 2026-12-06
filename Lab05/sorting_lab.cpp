
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
using namespace std;
using namespace chrono;

// MERGE SORT
void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;

    int mid = l + (r - l) / 2;

    mergeSort(a, l, mid);
    mergeSort(a, mid + 1, r);

    vector<int> temp;
    int i = l, j = mid + 1;

    while (i <= mid && j <= r) {
        if (a[i] <= a[j])
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }

    while (i <= mid) temp.push_back(a[i++]);
    while (j <= r) temp.push_back(a[j++]);

    for (int k = 0; k < (int)temp.size(); k++)
        a[l + k] = temp[k];
}

// PIVOT SELECTION
int choosePivot(vector<int>& a, int l, int r, int method) {
    if (method == 0)
        return l;

    if (method == 1) {
        static mt19937 rng(42);
        uniform_int_distribution<int> dist(l, r);
        return dist(rng);
    }

    int mid = l + (r - l) / 2;

    if (a[l] > a[mid]) swap(a[l], a[mid]);
    if (a[l] > a[r]) swap(a[l], a[r]);
    if (a[mid] > a[r]) swap(a[mid], a[r]);

    return mid;
}

// QUICK SORT
void quickSort(vector<int>& a, int l, int r, int method) {
    if (l >= r) return;

    int p = choosePivot(a, l, r, method);
    swap(a[p], a[r]);

    int pivot = a[r];
    int i = l - 1;

    for (int j = l; j < r; j++) {
        if (a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }

    swap(a[i + 1], a[r]);

    int pi = i + 1;

    quickSort(a, l, pi - 1, method);
    quickSort(a, pi + 1, r, method);
}

// BENCHMARK FUNCTION
double measure(vector<int> a, int method) {
    auto start = steady_clock::now();

    if (method == 3)
        mergeSort(a, 0, (int)a.size() - 1);
    else if (method == 4)
        sort(a.begin(), a.end());
    else
        quickSort(a, 0, (int)a.size() - 1, method);

    auto stop = steady_clock::now();

    return duration<double, milli>(stop - start).count();
}

int main() {
    const int N = 3000;

    mt19937 rng(42);
    uniform_int_distribution<int> dist(1, 100000);

    vector<int> randomData(N);

    for (int& x : randomData)
        x = dist(rng);

    vector<int> sortedData = randomData;
    sort(sortedData.begin(), sortedData.end());

    vector<int> nearlySorted = sortedData;

    for (int i = 0; i < N / 20; i++) {
        int x = rng() % N;
        int y = rng() % N;
        swap(nearlySorted[x], nearlySorted[y]);
    }

    vector<pair<string, vector<int>>> datasets = {
        {"Random", randomData},
        {"Sorted", sortedData},
        {"Nearly Sorted", nearlySorted}
    };

    string names[] = {
        "First Element",
        "Random Pivot",
        "Median of Three",
        "Merge Sort",
        "std::sort"
    };

    cout << "===== TASK 1: SORT VERIFICATION =====\n";

    for (auto data : datasets) {
        vector<int> expected = data.second;
        sort(expected.begin(), expected.end());

        cout << "\nDataset: " << data.first << endl;

        for (int method = 0; method < 5; method++) {
            vector<int> test = data.second;

            if (method == 3)
                mergeSort(test, 0, N - 1);
            else if (method == 4)
                sort(test.begin(), test.end());
            else
                quickSort(test, 0, N - 1, method);

            cout << names[method] << ": "
                 << (test == expected ? "PASSED" : "FAILED")
                 << endl;
        }
    }

    // TASK 2: BENCHMARK ON SORTED DATA
    cout << "\n===== TASK 2: SORTED DATA BENCHMARK =====\n";

    ofstream file("pivot_times.csv");
    file << "Algorithm,Time_ms\n";

    for (int method = 0; method < 5; method++) {
        double time = measure(sortedData, method);

        cout << names[method] << ": "
             << time << " ms" << endl;

        file << names[method] << ","
             << time << "\n";
    }

    file.close();

    // TASK 3: MASTER THEOREM
    cout << "\n===== TASK 3: MASTER THEOREM =====\n";

    cout << "T(n) = 2T(n/2) + n  => O(n log n)\n";
    cout << "T(n) = 2T(n/2) + 1  => O(n)\n";
    cout << "T(n) = 4T(n/2) + n  => O(n^2)\n";

    cout << "\n";

    return 0;
}
