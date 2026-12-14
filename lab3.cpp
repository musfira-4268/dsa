// Lab 3: Circular queue, silo simulation, priority vs FIFO
#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
using namespace std;

class CircularQueue {
    vector<int> d; int front = 0, count = 0;
public:
    CircularQueue(int cap) : d(cap) {}
    bool full() { return count == (int)d.size(); }   // count tells full vs empty
    bool empty() { return count == 0; }
    bool enqueue(int x) {
        if (full()) return false;
        d[(front + count) % d.size()] = x; count++;
        return true;
    }
    int dequeue() {                                  // caller checks empty() first
        int x = d[front]; front = (front + 1) % d.size(); count--;
        return x;
    }
};

struct Truck { int arrival; bool perishable; bool urgent = false; };
const int SERVICE = 8;                               // minutes per truck

// average waiting time of PERISHABLE trucks; if usePriority they are unloaded first
double simulate(vector<Truck>& t, int bays, bool usePriority) {
    auto cmp = [](Truck a, Truck b) {                // true = a has lower priority
        if (a.urgent != b.urgent) return !a.urgent;
        return a.arrival > b.arrival;
    };
    priority_queue<Truck, vector<Truck>, decltype(cmp)> waiting(cmp);
    priority_queue<int, vector<int>, greater<int>> bayFree;
    for (int i = 0; i < bays; i++) bayFree.push(0);
    size_t next = 0; long long total = 0; int count = 0;
    for (size_t served = 0; served < t.size(); served++) {
        int now = bayFree.top(); bayFree.pop();
        if (waiting.empty() && t[next].arrival > now) now = t[next].arrival;  // bay idle
        while (next < t.size() && t[next].arrival <= now) {
            Truck x = t[next++];
            x.urgent = x.perishable && usePriority;       // FIFO ignores priority
            waiting.push(x);
        }
        if (waiting.top().perishable) { total += now - waiting.top().arrival; count++; }
        waiting.pop();
        bayFree.push(now + SERVICE);
    }
    return (double)total / count;                    // avg wait of perishable trucks
}

int main() {
    CircularQueue q(3);                              // Task 1
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    cout << "full? " << q.full() << "  enqueue(4) ok? " << q.enqueue(4) << "\n";
    cout << "dequeue " << q.dequeue() << ", then enqueue(4) ok? " << q.enqueue(4) << "\n";
    while (!q.empty()) cout << q.dequeue() << " ";
    cout << "(empty? " << q.empty() << ")\n";

    srand(1);                                        // Task 2 and 3
    vector<Truck> trucks; int time = 0;
    for (int i = 0; i < 300; i++) {
        time += 1 + rand() % 6;                      // arrive every 1-6 min
        trucks.push_back({time, rand() % 4 == 0});   // 25% perishable
    }
    cout << "\nBays  FIFO  Priority  (avg wait of perishable trucks, minutes)\n";
    for (int b = 1; b <= 3; b++)
        cout << b << "     " << simulate(trucks, b, false) << "   " << simulate(trucks, b, true) << "\n";
}
