#ifndef ALGO_ENGINE_H
#define ALGO_ENGINE_H

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cstdlib>

using namespace std;

inline vector<int> parseIntList(const string& csv) {
    vector<int> out;
    stringstream ss(csv);
    string item;
    while (getline(ss, item, ',')) {
        if (!item.empty()) out.push_back(atoi(item.c_str()));
    }
    return out;
}

inline string vecToJSON(const vector<int>& v) {
    ostringstream ss;
    ss << "[";
    for (size_t i = 0; i < v.size(); i++) {
        ss << v[i];
        if (i + 1 < v.size()) ss << ",";
    }
    ss << "]";
    return ss.str();
}

// ==================== 1. SEARCHING ====================
inline string sequentialSearchJSON(vector<int> arr, int t) {
    ostringstream ss;
    ss << "{\"steps\":[";
    int foundIdx = -1;
    bool first = true;
    for (int i = 0; i < (int)arr.size(); i++) {
        if (!first) ss << ",";
        first = false;
        if (arr[i] == t) {
            foundIdx = i;
            ss << "{\"active\":-1,\"found\":" << i << "}";
            break;
        }
        ss << "{\"active\":" << i << ",\"found\":-1}";
    }
    ss << "],\"found\":" << foundIdx << "}";
    cout << "[Algo] SequentialSearch(" << t << ") -> " << foundIdx << "\n";
    return ss.str();
}

inline void binarySearchTrace(vector<int>& arr, int l, int r, int t, ostringstream& steps, bool& first, int& foundIdx) {
    if (l > r) return;
    int m = (l + r) / 2;
    if (!first) steps << ",";
    first = false;
    if (arr[m] == t) {
        foundIdx = m;
        steps << "{\"l\":" << l << ",\"r\":" << r << ",\"mid\":" << m << ",\"active\":" << m << ",\"found\":" << m << "}";
        return;
    }
    steps << "{\"l\":" << l << ",\"r\":" << r << ",\"mid\":" << m << ",\"active\":" << m << ",\"found\":-1}";
    if (t < arr[m]) binarySearchTrace(arr, l, m - 1, t, steps, first, foundIdx);
    else binarySearchTrace(arr, m + 1, r, t, steps, first, foundIdx);
}

inline string binarySearchJSON(vector<int> arr, int t) {
    ostringstream steps;
    bool first = true;
    int foundIdx = -1;
    binarySearchTrace(arr, 0, (int)arr.size() - 1, t, steps, first, foundIdx);
    ostringstream ss;
    ss << "{\"steps\":[" << steps.str() << "],\"found\":" << foundIdx << "}";
    cout << "[Algo] BinarySearch(" << t << ") -> " << foundIdx << "\n";
    return ss.str();
}

// ==================== 2. SORTING ====================
inline string selectionSortJSON(vector<int> arr) {
    int n = (int)arr.size();
    ostringstream steps;
    bool first = true;
    auto pushStep = [&](const vector<int>& cmp, const vector<int>& swp, int sortedUpTo) {
        if (!first) steps << ",";
        first = false;
        steps << "{\"arr\":" << vecToJSON(arr)
              << ",\"comparing\":" << vecToJSON(cmp)
              << ",\"swapping\":" << vecToJSON(swp)
              << ",\"sortedUpTo\":" << sortedUpTo << "}";
    };

    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int a = i + 1; a < n; a++) {
            pushStep({m, a}, {}, i - 1);
            if (arr[a] < arr[m]) m = a;
        }
        if (m != i) {
            pushStep({}, {i, m}, i - 1);
            swap(arr[i], arr[m]);
        }
        pushStep({}, {}, i);
    }
    pushStep({}, {}, n - 1);
    cout << "[Algo] SelectionSort(" << n << " items)\n";
    return "{\"steps\":[" + steps.str() + "],\"sorted\":" + vecToJSON(arr) + "}";
}

inline string bubbleSortJSON(vector<int> arr) {
    int n = (int)arr.size();
    ostringstream steps;
    bool first = true;
    auto pushStep = [&](const vector<int>& cmp, const vector<int>& swp, int sortedStart) {
        if (!first) steps << ",";
        first = false;
        steps << "{\"arr\":" << vecToJSON(arr)
              << ",\"comparing\":" << vecToJSON(cmp)
              << ",\"swapping\":" << vecToJSON(swp)
              << ",\"sortedStart\":" << sortedStart << "}";
    };

    for (int i = 0; i < n - 1; i++) {
        bool s = false;
        for (int j = 0; j < n - i - 1; j++) {
            pushStep({j, j + 1}, {}, n - i);
            if (arr[j] > arr[j + 1]) {
                pushStep({}, {j, j + 1}, n - i);
                swap(arr[j], arr[j + 1]);
                s = true;
            }
        }
        if (!s) break;
    }
    pushStep({}, {}, 0);
    cout << "[Algo] BubbleSort(" << n << " items)\n";
    return "{\"steps\":[" + steps.str() + "],\"sorted\":" + vecToJSON(arr) + "}";
}

// ==================== 3. HASHING ====================
class HashTable {
public:
    static const int SIZE = 7;
    vector<int> chainTable[SIZE];
    int linearTable[SIZE];

    HashTable() { clear(); }

    void clear() {
        for (int i = 0; i < SIZE; i++) {
            chainTable[i].clear();
            linearTable[i] = -1;
        }
    }

    int hashFunc(int k) { return ((k % SIZE) + SIZE) % SIZE; }

    string stateJSON() {
        ostringstream ss;
        ss << "{\"chain\":[";
        for (int i = 0; i < SIZE; i++) {
            ss << vecToJSON(chainTable[i]);
            if (i + 1 < SIZE) ss << ",";
        }
        ss << "],\"linear\":[";
        for (int i = 0; i < SIZE; i++) {
            ss << linearTable[i];
            if (i + 1 < SIZE) ss << ",";
        }
        ss << "]}";
        return ss.str();
    }

    string insertChainingJSON(int k) {
        int idx = hashFunc(k);
        chainTable[idx].push_back(k);
        cout << "[Hash] Chaining insert " << k << " at [" << idx << "]\n";
        return "{\"ok\":true,\"idx\":" + to_string(idx) + ",\"state\":" + stateJSON() + "}";
    }

    string searchChainingJSON(int k) {
        int idx = hashFunc(k);
        int pos = -1;
        for (int i = 0; i < (int)chainTable[idx].size(); i++) {
            if (chainTable[idx][i] == k) { pos = i; break; }
        }
        cout << "[Hash] Chaining search " << k << " -> bucket " << idx << " pos " << pos << "\n";
        return "{\"found\":" + string(pos != -1 ? "true" : "false") + ",\"idx\":" + to_string(idx) + ",\"pos\":" + to_string(pos) + "}";
    }

    string insertLinearJSON(int k) {
        int idx = hashFunc(k);
        ostringstream probes;
        bool placed = false;
        int placedPos = -1;
        for (int i = 0; i < SIZE; i++) {
            int pos = (idx + i) % SIZE;
            if (i > 0) probes << ",";
            probes << pos;
            if (linearTable[pos] == -1) {
                linearTable[pos] = k;
                placed = true;
                placedPos = pos;
                break;
            }
        }
        cout << "[Hash] Linear insert " << k << " -> " << placedPos << "\n";
        return "{\"ok\":" + string(placed ? "true" : "false") + ",\"startIdx\":" + to_string(idx) + ",\"placedPos\":" + to_string(placedPos) + ",\"probes\":[" + probes.str() + "],\"state\":" + stateJSON() + "}";
    }

    string searchLinearJSON(int k) {
        int idx = hashFunc(k);
        ostringstream probes;
        int foundPos = -1;
        for (int i = 0; i < SIZE; i++) {
            int pos = (idx + i) % SIZE;
            if (i > 0) probes << ",";
            probes << pos;
            if (linearTable[pos] == -1) break;
            if (linearTable[pos] == k) { foundPos = pos; break; }
        }
        cout << "[Hash] Linear search " << k << " -> " << foundPos << "\n";
        return "{\"found\":" + string(foundPos != -1 ? "true" : "false") + ",\"startIdx\":" + to_string(idx) + ",\"pos\":" + to_string(foundPos) + ",\"probes\":[" + probes.str() + "]}";
    }
};

// ==================== 4. GRAPH & DIJKSTRA ====================
struct Edge { int to, w; };

inline string dijkstraJSON() {
    const int n = 5;
    const int INF = 1000000000;
    const char* names[5] = {"A", "B", "C", "D", "E"};
    vector<vector<Edge>> adj(n);
    adj[0].push_back({1, 10}); adj[0].push_back({2, 3});
    adj[1].push_back({2, 1});  adj[2].push_back({1, 4});
    adj[1].push_back({3, 2});  adj[2].push_back({3, 8});
    adj[2].push_back({4, 2});  adj[3].push_back({4, 7});
    adj[4].push_back({3, 9});

    vector<int> dist(n, INF);
    vector<bool> visited(n, false);
    vector<string> parent(n, "");
    dist[0] = 0;

    ostringstream steps;
    bool first = true;
    auto distJSON = [&]() {
        ostringstream d;
        d << "[";
        for (int i = 0; i < n; i++) {
            if (i > 0) d << ",";
            d << (dist[i] >= INF ? -1 : dist[i]);
        }
        d << "]";
        return d.str();
    };
    auto parJSON = [&]() {
        ostringstream p;
        p << "[";
        for (int i = 0; i < n; i++) {
            if (i > 0) p << ",";
            p << "\"" << parent[i] << "\"";
        }
        p << "]";
        return p.str();
    };

    vector<string> visOrder;
    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] >= INF) break;
        visited[u] = true;
        visOrder.push_back(names[u]);

        if (!first) steps << ",";
        first = false;
        steps << "{\"type\":\"visit\",\"u\":\"" << names[u] << "\",\"dist\":" << distJSON() << ",\"parent\":" << parJSON() << "}";

        for (size_t k = 0; k < adj[u].size(); k++) {
            Edge e = adj[u][k];
            if (!visited[e.to] && dist[u] + e.w < dist[e.to]) {
                dist[e.to] = dist[u] + e.w;
                parent[e.to] = names[u];
                steps << ",{\"type\":\"relax\",\"u\":\"" << names[u] << "\",\"v\":\"" << names[e.to] << "\",\"w\":" << e.w << ",\"dist\":" << distJSON() << ",\"parent\":" << parJSON() << "}";
            }
        }
    }
    cout << "[Algo] Dijkstra from A complete\n";
    return "{\"steps\":[" + steps.str() + "],\"dist\":" + distJSON() + "}";
}

#endif
