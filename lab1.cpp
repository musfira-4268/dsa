// Lab 1: Searching and sorting benchmark
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
using namespace std;

int linearSearch(vector<int>& a, int key) {
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] == key) return i;
    return -1;
}
int binarySearch(vector<int>& a, int key) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;          // avoids overflow of (lo+hi)
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
long long insertionSort(vector<int>& a) {      // returns number of comparisons
    long long cmp = 0;
    for (int i = 1; i < (int)a.size(); i++) {
        int k = a[i], j = i - 1;
        while (j >= 0) { cmp++; if (a[j] <= k) break; a[j + 1] = a[j]; j--; }
        a[j + 1] = k;
    }
    return cmp;
}
void selectionSort(vector<int>& a) {
    for (int i = 0; i + 1 < (int)a.size(); i++) {
        int m = i;
        for (int j = i + 1; j < (int)a.size(); j++) if (a[j] < a[m]) m = j;
        swap(a[i], a[m]);
    }
}
template <class F> double ms(F f) {
    auto t0 = chrono::steady_clock::now();
    f();
    return chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
}
vector<int> randomVec(int n) {
    vector<int> v(n);
    for (int& x : v) x = rand();
    return v;
}

int main() {
    srand(42);
    cout << "Task 1: 1,000,000 searches (ms)\nn  linear  binary\n";
    for (int n : {1000, 5000, 10000}) {
        vector<int> a = randomVec(n);
        sort(a.begin(), a.end());
        volatile int sink = 0;
        double tl = ms([&] { for (int q = 0; q < 1000000; q++) sink = linearSearch(a, a[q % n]); });
        double tb = ms([&] { for (int q = 0; q < 1000000; q++) sink = binarySearch(a, a[q % n]); });
        cout << n << "  " << tl << "  " << tb << "\n";
    }
    cout << "\nTask 2: sorting time (ms)\nn  insertion  selection  std::sort\n";
    for (int n : {1000, 5000, 10000, 20000, 40000}) {
        vector<int> base = randomVec(n), a = base, b = base, c = base;
        double t1 = ms([&] { insertionSort(a); });
        double t2 = ms([&] { selectionSort(b); });
        double t3 = ms([&] { sort(c.begin(), c.end()); });
        cout << n << "  " << t1 << "  " << t2 << "  " << t3 << "\n";
    }
    cout << "\nTask 3: insertion sort comparisons (n=1000)\n";
    vector<int> s = randomVec(1000);
    sort(s.begin(), s.end());
    vector<int> r(s.rbegin(), s.rend()), x = randomVec(1000);
    cout << "sorted=" << insertionSort(s) << " reverse=" << insertionSort(r)
         << " random=" << insertionSort(x) << "\n";
}
