#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

class Graph {
public:
    int Vertices;
    vector<pair<vector<int>, vector<int>>> neighbours;

    Graph(int v) {
        Vertices = v;
        neighbours.resize(Vertices);
    }

    void addEdge(int u, int v, int w) {
        if (u < 0 || u >= Vertices || v < 0 || v >= Vertices) {
            cout << "Invalid vertex" << endl;
            return;
        }
        neighbours[u].first.push_back(v);
        neighbours[v].first.push_back(u);
        neighbours[u].second.push_back(w);
        neighbours[v].second.push_back(w);
        cout << "Edge Created" << endl;
    }
    int findParent(int node, vector<int>& parent) {
        while (parent[node] != node) {
            parent[node] = parent[parent[node]];
            node = parent[node];
        }
        return node;
    }
    void uniteSets(int a, int b, vector<int>& parent) {
        int rootA = findParent(a, parent);
        int rootB = findParent(b, parent);
        if (rootA != rootB) {
            parent[rootB] = rootA;
        }
    }
    int primsMST(int start) {
        vector<bool> inMST(Vertices, false);
        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > pq;

        int totalCost = 0;
        pq.push({0, {start, -1}});

        cout << "\n--- Prim's MST Edges ---" << endl;

        while (!pq.empty()) {
            int w = pq.top().first;
            int u = pq.top().second.first;
            int par = pq.top().second.second;
            pq.pop();

            if (inMST[u]) {
                continue;
            }

            inMST[u] = true;
            totalCost += w;

            if (par != -1) {
                cout << par << " - " << u << " (Weight: " << w << ")" << endl;
            }

            int deg = (int)neighbours[u].first.size();
            for (int i = 0; i < deg; i++) {
                int v = neighbours[u].first[i];
                int edgeWeight = neighbours[u].second[i];

                if (!inMST[v]) {
                    pq.push({edgeWeight, {v, u}});
                }
            }
        }

        cout << "Prim's Total MST Cost: " << totalCost << endl;
        return totalCost;
    }
    int kruskalMST(vector<pair<int, int>>& chosenEdges) {
        chosenEdges.clear();
        vector<pair<int, pair<int, int>>> edges;

        // Har undirected edge ko ek baar collect karna (u < v)
        for (int u = 0; u < Vertices; u++) {
            int deg = (int)neighbours[u].first.size();
            for (int i = 0; i < deg; i++) {
                int v = neighbours[u].first[i];
                int w = neighbours[u].second[i];
                if (u < v) {
                    edges.push_back({w, {u, v}});
                }
            }
        }
        int totalEdges = (int)edges.size();
        for (int i = 0; i < totalEdges; i++) {
            for (int j = 0; j < totalEdges - 1 - i; j++) {
                if (edges[j].first > edges[j + 1].first) {
                    pair<int, pair<int, int>> temp = edges[j];
                    edges[j] = edges[j + 1];
                    edges[j + 1] = temp;
                }
            }
        }
        vector<int> parent(Vertices);
        for (int i = 0; i < Vertices; i++) {
            parent[i] = i;
        }
        int totalCost = 0;
        cout << "\n--- Kruskal's MST Edges (In Order Chosen) ---" << endl;

        for (int i = 0; i < totalEdges; i++) {
            int w = edges[i].first;
            int u = edges[i].second.first;
            int v = edges[i].second.second;

            if (findParent(u, parent) != findParent(v, parent)) {
                uniteSets(u, v, parent);
                totalCost += w;
                int a = (u < v) ? u : v;
                int b = (u < v) ? v : u;
                chosenEdges.push_back({a, b});
                cout << u << " - " << v << " (Weight: " << w << ")" << endl;
            }
        }
        cout << "Kruskal's Total MST Cost: " << totalCost << endl;
        return totalCost;
    }

    void compareMST(int primCost, int kruskalCost, vector<pair<int, int>>& kruskalEdges) {
        cout << "\n--- Comparison ---" << endl;

        if (primCost == kruskalCost) {
            cout << "MST Cost: SAME (" << primCost << ")" << endl;
        } else {
            cout << "MST Cost: DIFFERENT (Prim = " << primCost << ", Kruskal = " << kruskalCost << ")" << endl;
        }
        vector<bool> inMST(Vertices, false);
        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > pq;

        vector<pair<int, int>> primEdges;
        pq.push({0, {0, -1}});

        while (!pq.empty()) {
            int w = pq.top().first;
            int u = pq.top().second.first;
            int par = pq.top().second.second;
            pq.pop();

            if (inMST[u]) {
                continue;
            }
            inMST[u] = true;

            if (par != -1) {
                int a = (par < u) ? par : u;
                int b = (par < u) ? u : par;
                primEdges.push_back({a, b});
            }

            int deg = (int)neighbours[u].first.size();
            for (int i = 0; i < deg; i++) {
                int v = neighbours[u].first[i];
                int edgeWeight = neighbours[u].second[i];
                if (!inMST[v]) {
                    pq.push({edgeWeight, {v, u}});
                }
            }
        }

        bool sameEdges = true;
        if (primEdges.size() != kruskalEdges.size()) {
            sameEdges = false;
        } else {
            for (int i = 0; i < (int)primEdges.size(); i++) {
                bool found = false;
                for (int j = 0; j < (int)kruskalEdges.size(); j++) {
                    if (primEdges[i].first == kruskalEdges[j].first &&
                        primEdges[i].second == kruskalEdges[j].second) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    sameEdges = false;
                    break;
                }
            }
        }

        if (sameEdges) {
            cout << "Set of Edges: IDENTICAL" << endl;
        } else {
            cout << "Set of Edges: DIFFERENT (different edge set, same minimum cost possible)" << endl;
        }
    }
};

int main() {
    Graph g(5);
    g.addEdge(0, 1, 10);
    g.addEdge(1, 2, 1);
    g.addEdge(2, 3, 2);
    g.addEdge(3, 1, 5);
    g.addEdge(0, 4, 4); 

    int primCost = g.primsMST(0);

    vector<pair<int, int>> kruskalEdges;
    int kruskalCost = g.kruskalMST(kruskalEdges);

    g.compareMST(primCost, kruskalCost, kruskalEdges);

    return 0;
}