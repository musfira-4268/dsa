// Lab 6: Hash tables - chaining, linear probing with tombstones, word count
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <cstdlib>
using namespace std;

const int SIZE = 10007;                              // prime table size

struct ChainTable {                                  // separate chaining: key -> name
    vector<list<pair<int, string>>> t = vector<list<pair<int, string>>>(SIZE);
    void put(int k, string v) { t[k % SIZE].push_back({k, v}); }
    int probes = 0;
    bool get(int k) {
        for (auto& p : t[k % SIZE]) { probes++; if (p.first == k) return true; }
        probes++;
        return false;
    }
};

struct ProbeTable {                                  // linear probing + tombstones
    enum { EMPTY, FULL, DELETED };
    vector<int> key = vector<int>(SIZE), state = vector<int>(SIZE, EMPTY);
    int probes = 0;
    void put(int k) {
        int i = k % SIZE;
        while (state[i] == FULL) i = (i + 1) % SIZE;
        key[i] = k; state[i] = FULL;
    }
    bool get(int k) {
        int i = k % SIZE;
        while (state[i] != EMPTY) {                  // DELETED slots do NOT stop the search
            probes++;
            if (state[i] == FULL && key[i] == k) return true;
            i = (i + 1) % SIZE;
        }
        probes++;
        return false;
    }
    void remove(int k) {
        int i = k % SIZE;
        while (state[i] != EMPTY) {
            if (state[i] == FULL && key[i] == k) { state[i] = DELETED; return; }
            i = (i + 1) % SIZE;
        }
    }
};

int main() {
    srand(3);
    cout << "Task 1: average probes per successful search\nload  chaining  linear probing\n";
    for (double load : {0.5, 0.7, 0.9}) {
        ChainTable c; ProbeTable p;
        int n = load * SIZE;
        vector<int> keys;
        for (int i = 0; i < n; i++) {
            int k = i * 7919 + rand() % 7919;        // distinct keys
            keys.push_back(k); c.put(k, "student"); p.put(k);
        }
        for (int k : keys) { c.get(k); p.get(k); }
        cout << load << "   " << (double)c.probes / n << "     " << (double)p.probes / n << "\n";
    }
    ProbeTable p;                                    // tombstone demo (10, 10+SIZE collide)
    p.put(10); p.put(10 + SIZE);
    p.remove(10);
    cout << "\nafter deleting 10, still find colliding key? " << p.get(10 + SIZE) << "\n";

    // Task 2: word frequency (pass a text file, or a built-in sample is used)
    string text = "the crop needs the water and the soil and the seed";
    cout << "\nTask 2: word frequency (top 10)\n";
    unordered_map<string, int> freq;
    // to use a file: ifstream f("book.txt"); string w; while (f >> w) freq[w]++;
    string w;
    for (char ch : text + " ") { if (ch == ' ') { if (!w.empty()) freq[w]++; w.clear(); } else w += ch; }
    vector<pair<string, int>> v(freq.begin(), freq.end());
    sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });
    for (int i = 0; i < (int)v.size() && i < 10; i++) cout << v[i].first << " " << v[i].second << "\n";

    cout << "\nTask 3: prime size spreads keys evenly. With size 100, keys that are multiples\n"
            "of 10 land only in 10 slots; with prime 101 they use all slots.\n";
}
