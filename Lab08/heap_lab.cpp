
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
#include <string>
using namespace std;

// =====================================
// MAX HEAP
// =====================================

class MaxHeap {
private:
    vector<int> heap;

    // Move element upward
    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[parent] >= heap[index])
                break;

            swap(heap[parent], heap[index]);
            index = parent;
        }
    }

    // Move element downward
    void siftDown(int index, int size) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < size &&
                heap[left] > heap[largest])
                largest = left;

            if (right < size &&
                heap[right] > heap[largest])
                largest = right;

            if (largest == index)
                break;

            swap(heap[index], heap[largest]);
            index = largest;
        }
    }

public:
    // Insert element
    void insert(int value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

    // Remove maximum element
    int extractMax() {
        if (heap.empty()) {
            cout << "Heap is empty!\n";
            return -1;
        }

        int maximum = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
            siftDown(0, heap.size());

        return maximum;
    }

    // Display heap
    void display() {
        for (int value : heap)
            cout << value << " ";

        cout << "\n";
    }
};

// =====================================
// BUILD HEAP IN O(N)
// =====================================

void buildHeap(vector<int>& arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        int index = i;

        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < n && arr[left] > arr[largest])
                largest = left;

            if (right < n && arr[right] > arr[largest])
                largest = right;

            if (largest == index)
                break;

            swap(arr[index], arr[largest]);
            index = largest;
        }
    }
}

// =====================================
// HEAP SORT
// =====================================

void heapSort(vector<int>& arr) {
    buildHeap(arr);

    int n = arr.size();

    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);

        int index = 0;

        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < i && arr[left] > arr[largest])
                largest = left;

            if (right < i && arr[right] > arr[largest])
                largest = right;

            if (largest == index)
                break;

            swap(arr[index], arr[largest]);
            index = largest;
        }
    }
}

// =====================================
// TOP 10 LARGEST NUMBERS
// =====================================

vector<int> findTop10(const vector<int>& numbers) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int num : numbers) {
        if (minHeap.size() < 10) {
            minHeap.push(num);
        }
        else if (num > minHeap.top()) {
            minHeap.pop();
            minHeap.push(num);
        }
    }

    vector<int> result;

    while (!minHeap.empty()) {
        result.push_back(minHeap.top());
        minHeap.pop();
    }

    sort(result.rbegin(), result.rend());

    return result;
}

// =====================================
// MIN PRIORITY QUEUE TASK SCHEDULING
// =====================================

void taskScheduling() {
    priority_queue<int, vector<int>, greater<int>> tasks;

    tasks.push(5);
    tasks.push(2);
    tasks.push(8);
    tasks.push(1);
    tasks.push(4);

    cout << "Tasks executed by priority:\n";

    while (!tasks.empty()) {
        cout << "Task priority: " << tasks.top() << "\n";
        tasks.pop();
    }
}

// =====================================
// MAIN FUNCTION
// =====================================

int main() {

    cout << "===== DSA LAB 08 =====\n";
    cout << "HEAPS AND HEAP SORT\n\n";

    // TASK 1: MAX HEAP
    cout << "1. MAX HEAP\n";

    MaxHeap h;

    h.insert(40);
    h.insert(20);
    h.insert(60);
    h.insert(10);
    h.insert(50);

    cout << "Heap elements: ";
    h.display();

    cout << "Maximum element: " << h.extractMax() << "\n";

    cout << "After extraction: ";
    h.display();

    // TASK 2: BUILD HEAP
    cout << "\n2. BUILD HEAP\n";

    vector<int> arr = {4, 10, 3, 5, 1, 20, 15};

    buildHeap(arr);

    cout << "Max Heap: ";

    for (int x : arr)
        cout << x << " ";

    cout << "\n";

    // TASK 3: HEAP SORT
    cout << "\n3. HEAP SORT\n";

    vector<int> data = {12, 11, 13, 5, 6, 7, 2};

    heapSort(data);

    cout << "Sorted array: ";

    for (int x : data)
        cout << x << " ";

    cout << "\n";

    if (is_sorted(data.begin(), data.end()))
        cout << "Verification successful!\n";
    else
        cout << "Sorting failed!\n";

    // TASK 4: TOP 10 FROM ONE MILLION
    cout << "\n4. TOP 10 LARGEST NUMBERS\n";

    vector<int> numbers;
    mt19937 generator(42);
    uniform_int_distribution<int> dist(1, 10000000);

    for (int i = 0; i < 1000000; i++)
        numbers.push_back(dist(generator));

    vector<int> top10 = findTop10(numbers);

    cout << "Top 10 largest values:\n";

    for (int x : top10)
        cout << x << " ";

    cout << "\n";

    // Verify against full sorting
    vector<int> sortedNumbers = numbers;

    sort(sortedNumbers.begin(), sortedNumbers.end());

    cout << "Verification against full sorting: ";

    bool correct = true;

    for (int i = 0; i < 10; i++) {
        if (top10[i] != sortedNumbers[sortedNumbers.size() - 1 - i])
            correct = false;
    }

    cout << (correct ? "PASSED\n" : "FAILED\n");

    // TASK 5: PRIORITY QUEUE
    cout << "\n5. MIN PRIORITY QUEUE\n";

    taskScheduling();

    cout << "\n";

    return 0;
}
