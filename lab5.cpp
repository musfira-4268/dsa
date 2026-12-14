// Lab 5: Merge sort and quick sort (3 pivot strategies)
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
using namespace std;

void mergeSort(vector<int>& a, vector<int>& tmp, int lo, int hi) {   // sorts a[lo..hi)
    if (hi - lo < 2) return;
    int mid = (lo + hi) / 2;
    mergeSort(a, tmp, lo, mid);
    mergeSort(a, tmp, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];  // <= keeps it stable
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; k++) a[k] = tmp[k];
}

// mode 0 = first element, 1 = random, 2 = median of three
void quickSort(vector<int>& a, int lo, int hi, int mode) {          // sorts a[lo..hi]
    if (lo >= hi) return;
    int p = lo;
    if (mode == 1) p = lo + rand() % (hi - lo + 1);
    if (mode == 2) {
        int mid = (lo + hi) / 2;
        int x = a[lo], y = a[mid], z = a[hi];
        if ((x <= y && y <= z) || (z <= y && y <= x)) p = mid;
        else if ((y <= x && x <= z) || (z <= x && x <= y)) p = lo;
        else p = hi;
    }
    swap(a[p], a[hi]);
    int pivot = a[hi], i = lo;
    for (int j = lo; j < hi; j++) if (a[j] < pivot) swap(a[i++], a[j]);
    swap(a[i], a[hi]);
    quickSort(a, lo, i - 1, mode);
    quickSort(a, i + 1, hi, mode);
}

template <class F> double ms(F f) {
    auto t0 = chrono::steady_clock::now();
    f();
    return chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
}

int main() {
    srand(7);
    vector<int> v(1000);                             // Task 1: check against std::sort
    for (int& x : v) x = rand() % 500;
    vector<int> ref = v, m = v, q = v, tmp(v.size());
    sort(ref.begin(), ref.end());
    mergeSort(m, tmp, 0, m.size());
    quickSort(q, 0, q.size() - 1, 2);
    cout << "merge sort correct: " << (m == ref) << "  quick sort correct: " << (q == ref) << "\n\n";

    cout << "Task 2: time in ms\nn  | sorted input: first random median3 | random input: first random median3 | merge(random)\n";
    for (int n : {1000, 2000, 4000, 8000, 16000}) {
        vector<int> rnd(n), srt;
        for (int& x : rnd) x = rand();
        srt = rnd; sort(srt.begin(), srt.end());
        cout << n << " | ";
        for (int mode = 0; mode < 3; mode++) { vector<int> a = srt; cout << ms([&] { quickSort(a, 0, n - 1, mode); }) << " "; }
        cout << "| ";
        for (int mode = 0; mode < 3; mode++) { vector<int> a = rnd; cout << ms([&] { quickSort(a, 0, n - 1, mode); }) << " "; }
        vector<int> a = rnd, t(n);
        cout << "| " << ms([&] { mergeSort(a, t, 0, n); }) << "\n";
    }
    cout << "\nTask 3: master theorem T(n) = a T(n/b) + f(n)\n"
            "1) T(n)=2T(n/2)+n  -> n^(log2 2)=n = f(n)   -> Theta(n log n)\n"
            "2) T(n)=4T(n/2)+n  -> n^2 > f(n)            -> Theta(n^2)\n"
            "3) T(n)=T(n/2)+1   -> n^0 = f(n)            -> Theta(log n)\n";
}
