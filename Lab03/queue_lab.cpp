
#include <iostream>
#include <vector>
#include <queue>
#include <deque>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;

// TASK 1: Circular Queue
template <typename T>
class CircularQueue {
    vector<T> arr;
    int front, rear, count, capacity;

public:
    CircularQueue(int size) {
        capacity = size;
        arr.resize(size);
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == capacity;
    }

    void enqueue(T value) {
        if (isFull()) {
            cout << "Queue is Full!\n";
            return;
        }

        rear = (rear + 1) % capacity;
        arr[rear] = value;
        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is Empty!\n";
            return;
        }

        front = (front + 1) % capacity;
        count--;
    }

    T getFront() {
        return arr[front];
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is Empty\n";
            return;
        }

        for (int i = 0; i < count; i++)
            cout << arr[(front + i) % capacity] << " ";

        cout << endl;
    }
};

// Truck structure
struct Truck {
    int id;
    int arrival;
    int priority;
};

// TASK 2: Silo Simulation
double simulateFIFO(vector<Truck> trucks, int bays) {
    vector<int> available(bays, 0);
    double totalWaiting = 0;

    for (auto t : trucks) {
        int bay = min_element(
            available.begin(), available.end()
        ) - available.begin();

        int start = max(t.arrival, available[bay]);

        totalWaiting += start - t.arrival;
        available[bay] = start + 8;
    }

    return totalWaiting / trucks.size();
}

// TASK 3: Priority Scheduler

double simulatePriority(vector<Truck> trucks, int bays) {
    auto cmp = [](const Truck& a, const Truck& b) {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.arrival > b.arrival;
    };

    priority_queue<Truck, vector<Truck>, decltype(cmp)> pq(cmp);

    vector<int> available(bays, 0);
    double totalWaiting = 0;

    int index = 0;
    int n = trucks.size();
    int currentTime = 0;

    while (index < n || !pq.empty()) {

        int nextBay = *min_element(
            available.begin(), available.end()
        );

        currentTime = max(currentTime, nextBay);

        while (index < n &&
               trucks[index].arrival <= currentTime) {
            pq.push(trucks[index]);
            index++;
        }

        if (pq.empty()) {
            currentTime = trucks[index].arrival;
            continue;
        }

        int bay = min_element(
            available.begin(), available.end()
        ) - available.begin();

        Truck t = pq.top();
        pq.pop();

        totalWaiting += currentTime - t.arrival;

        available[bay] = currentTime + 8;
    }

    return totalWaiting / n;
}


int main() {

    // TASK 1
    cout << "===== TASK 1: CIRCULAR QUEUE =====\n";

    CircularQueue<int> q(5);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);

    cout << "Queue Elements: ";
    q.display();

    q.dequeue();

    cout << "After Dequeue: ";
    q.display();

    cout << "Front Element: " << q.getFront() << endl;
    cout << "Is Full: " << q.isFull() << endl;
    cout << "Is Empty: " << q.isEmpty() << endl;

    // Standard Queue and Deque
    cout << "\n===== STL QUEUE AND DEQUE =====\n";

    queue<int> normalQueue;
    normalQueue.push(100);
    normalQueue.push(200);
    normalQueue.push(300);

    cout << "Queue Front: " << normalQueue.front() << endl;
    normalQueue.pop();
    cout << "After Pop: " << normalQueue.front() << endl;

    deque<int> dq;
    dq.push_back(10);
    dq.push_back(20);
    dq.push_front(5);

    cout << "Deque: ";
    for (int x : dq)
        cout << x << " ";

    cout << endl;

    // Generate truck arrivals
    mt19937 rng(42);
    uniform_int_distribution<int> arrivalDist(0, 100);
    uniform_int_distribution<int> priorityDist(1, 3);

    vector<Truck> trucks;

    for (int i = 1; i <= 30; i++) {
        trucks.push_back({
            i,
            arrivalDist(rng),
            priorityDist(rng)
        });
    }

    sort(trucks.begin(), trucks.end(),
        [](Truck a, Truck b) {
            return a.arrival < b.arrival;
        });

    // TASK 2
    cout << "\n===== TASK 2: SILO SIMULATION =====\n";

    cout << fixed << setprecision(2);

    for (int bays = 1; bays <= 3; bays++) {
        double waiting = simulateFIFO(trucks, bays);

        cout << bays << " Bay(s) Average Waiting Time: "
             << waiting << " minutes\n";
    }

    // TASK 3
    cout << "\n===== TASK 3: PRIORITY VS FIFO =====\n";

    for (int bays = 1; bays <= 3; bays++) {
        double fifo = simulateFIFO(trucks, bays);
        double priority = simulatePriority(trucks, bays);

        cout << "\nBays: " << bays << endl;
        cout << "FIFO Waiting Time: "
             << fifo << " minutes\n";

        cout << "Priority Waiting Time: "
             << priority << " minutes\n";
    }

    return 0;
}
