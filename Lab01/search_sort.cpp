
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
using namespace std;
using namespace chrono;

// Linear Search
int linearSearch(const vector<int>& a, int key) {
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] == key) return i;
    return -1;
}
// Binary Search
int binarySearch(const vector<int>& a, int key) {
    int low = 0, high = (int)a.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (a[mid] == key) return mid;
        if (a[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Insertion Sort
long long insertionSort(vector<int>& a) {
    long long comparisons = 0;

    for (int i = 1; i < (int)a.size(); i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (a[j] > key) {
                a[j + 1] = a[j];
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
    }
    return comparisons;
}

// Selection Sort
void selectionSort(vector<int>& a) {
    for (int i = 0; i < (int)a.size() - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < (int)a.size(); j++) {
            if (a[j] < a[minIndex])
                minIndex = j;
        }
        swap(a[i], a[minIndex]);
    }
}

int main() {
    mt19937 rng(42);

    // TASK 1: Search Benchmark
    cout << "===== TASK 1: SEARCH BENCHMARK =====\n";

    vector<int> arr(100);
    for (int i = 0; i < 100; i++)
        arr[i] = i * 10;

    const int queries = 1000000;
    volatile long long result = 0;

    auto start = steady_clock::now();

    for (int i = 0; i < queries; i++)
        result += linearSearch(arr, (i % 100) * 10);

    auto end = steady_clock::now();
    double linearTime =
        duration<double, milli>(end - start).count();

    start = steady_clock::now();

    for (int i = 0; i < queries; i++)
        result += binarySearch(arr, (i % 100) * 10);

    end = steady_clock::now();
    double binaryTime =
        duration<double, milli>(end - start).count();

    cout << "Queries: " << queries << endl;
    cout << "Linear Search: " << linearTime << " ms\n";
    cout << "Binary Search: " << binaryTime << " ms\n";

    // TASK 2: Sorting Benchmark
    cout << "\n===== TASK 2: SORTING BENCHMARK =====\n";

    ofstream file("times.csv");
    file << "N,InsertionSort,SelectionSort,StdSort\n";

    vector<int> sizes = {
        1000, 2000, 5000, 10000, 20000,
        50000, 100000
    };

    for (int n : sizes) {
        vector<int> original(n);

        for (int& x : original)
            x = (int)rng();

        double insertionTime = -1;
        double selectionTime = -1;

        // Quadratic sorts are limited to 10000 elements
        if (n <= 10000) {
            vector<int> a = original;

            start = steady_clock::now();
            insertionSort(a);
            end = steady_clock::now();

            insertionTime =
                duration<double, milli>(end - start).count();

            a = original;

            start = steady_clock::now();
            selectionSort(a);
            end = steady_clock::now();

            selectionTime =
                duration<double, milli>(end - start).count();
        }

        vector<int> a = original;

        start = steady_clock::now();
        sort(a.begin(), a.end());
        end = steady_clock::now();

        double stdTime =
            duration<double, milli>(end - start).count();

        file << n << "," << insertionTime << ","
             << selectionTime << "," << stdTime << "\n";

        cout << "N = " << n
             << " | Insertion = " << insertionTime
             << " | Selection = " << selectionTime
             << " | std::sort = " << stdTime << " ms\n";
    }

    file.close();

    // TASK 3: Insertion Sort Comparisons
    cout << "\n===== TASK 3: INSERTION COMPARISONS =====\n";

    int n = 100;
    vector<int> sorted(n), reversed(n), randomData(n);

    for (int i = 0; i < n; i++) {
        sorted[i] = i;
        reversed[i] = n - i;
        randomData[i] = (int)rng() % 1000;
    }

    cout << "Sorted data comparisons: "
         << insertionSort(sorted) << endl;

    cout << "Reverse data comparisons: "
         << insertionSort(reversed) << endl;

    cout << "Random data comparisons: "
         << insertionSort(randomData) << endl;

    cout << "\nAll tasks completed!\n";
    cout << "Results saved in times.csv\n";

    return 0;
}