#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

// Find the parent of a node
int findParent(int node, vector<int>& parent) {
    if (parent[node] == node)
        return node;

    return parent[node] = findParent(parent[node], parent);
}

// Union two sets
void unionSets(int u, int v, vector<int>& parent, vector<int>& rank) {
    u = findParent(u, parent);
    v = findParent(v, parent);

    if (u != v) {
        if (rank[u] < rank[v])
            swap(u, v);

        parent[v] = u;

        if (rank[u] == rank[v])
            rank[u]++;
    }
}

int main() {
    int V, E;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);

    cout << "Enter edges (source destination weight):\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
    }

    // Sort edges by increasing weight
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) {
        return a.weight < b.weight;
    });

    vector<int> parent(V);
    vector<int> rank(V, 0);

    // Initially, every vertex is its own parent
    for (int i = 0; i < V; i++)
        parent[i] = i;

    int mstWeight = 0;
    int edgesUsed = 0;

    cout << "\nEdges in Minimum Spanning Tree:\n";

    for (Edge edge : edges) {
        int u = findParent(edge.u, parent);
        int v = findParent(edge.v, parent);

        // Include edge if it doesn't form a cycle
        if (u != v) {
            cout << edge.u << " - " << edge.v
                 << " : " << edge.weight << endl;

            mstWeight += edge.weight;
            unionSets(u, v, parent, rank);
            edgesUsed++;

            if (edgesUsed == V - 1)
                break;
        }
    }

    cout << "Minimum Cost = " << mstWeight << endl;

    return 0;
}
