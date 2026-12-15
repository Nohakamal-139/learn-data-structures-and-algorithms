#include<iostream>
#include<vector>
using namespace std;
int sequential(vector<int>& arr, int t) {
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] == t) return i;
    }
    return -1;
}
int binary(vector<int>& arr, int l, int r, int t) {
    if (l > r) return -1;
    int m = (l + r) / 2;
    if (arr[m] == t) return m;
    if (t < arr[m]) return binary(arr, l, m - 1, t);
    else return binary(arr, m + 1, r, t);
} 
void selection(vector<int>& arr){
    int n = arr.size();
    for(int i=0;i<n-1;i++){
        int m = i;
        for(int a = i+1;a<n;a++){
            if(arr[a]<arr[m])m =a;

        }
        if(m !=i)swap(arr[i],arr[m]);
    }
}
void bubble(vector<int>& arr){
    int n = arr.size();
    for(int i =0 ;i<n-1;i++){
        bool s = false;
        for(int j = 0; j < n - i - 1; j++){
            if(arr[j]>arr[j+1]){
                swap(arr[j],arr[j+1]);
                s = true;
            }
        }
        if(!s)break;
    }
}
class HashTable {
public:
    static const int SIZE = 7;
    vector<int> chainTable[SIZE];
    int linearTable[SIZE];

    HashTable() {
        for (int i = 0; i < SIZE; i++) linearTable[i] = -1;
    }

    int hashFunc(int k) { return ((k % SIZE) + SIZE) % SIZE; }
    void insertChaining(int k) {
        chainTable[hashFunc(k)].push_back(k);
    }
    bool searchChaining(int k) {
        int idx = hashFunc(k);
        for (int x : chainTable[idx]) {
            if (x == k) return true;
        }
        return false;
    }
    bool insertLinear(int k) {
        int idx = hashFunc(k);
        for (int i = 0; i < SIZE; i++) {
            int pos = (idx + i) % SIZE;
            if (linearTable[pos] == -1) {
                linearTable[pos] = k;
                return true;
            }
        }
        return false; 
    }
    int searchLinear(int k) {
        int idx = hashFunc(k);
        for (int i = 0; i < SIZE; i++) {
            int pos = (idx + i) % SIZE;
            if (linearTable[pos] == -1) return -1;
            if (linearTable[pos] == k) return pos;
        }
        return -1;
    }
};
struct Edge { int to, w; };

vector<int> dijkstra(int n, vector<vector<Edge>>& adj, int start) {
    const int INF = 1e9;
    vector<int> dist(n, INF);
    vector<bool> visited(n, false);
    dist[start] = 0;

    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        for (auto& e : adj[u]) {
            if (dist[u] + e.w < dist[e.to]) {
                dist[e.to] = dist[u] + e.w;
            }
        }
    }
    return dist;
}