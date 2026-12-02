#include <iostream>
using namespace std;

#define INF 99999

void floydWarshall(int graph[][10], int V)
{
    int dist[10][10];

    // Copy graph into distance matrix
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            dist[i][j] = graph[i][j];

    // Floyd-Warshall algorithm
    for (int k = 0; k < V; k++)
    {
        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                if (dist[i][k] != INF && dist[k][j] != INF)
                {
                    dist[i][j] = min(dist[i][j],
                                     dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // Print shortest distances
    cout << "\nShortest distance matrix:\n";

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            if (dist[i][j] == INF)
                cout << "INF ";
            else
                cout << dist[i][j] << " ";
        }
        cout << endl;
    }
}

int main()
{
    int V;

    cout << "Enter number of vertices: ";
    cin >> V;

    int graph[10][10];

    cout << "Enter the adjacency matrix:\n";
    cout << "(Enter 99999 for no direct edge)\n";

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            cin >> graph[i][j];
        }
    }

    floydWarshall(graph, V);

    return 0;
}
