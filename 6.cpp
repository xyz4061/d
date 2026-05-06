#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// Structure to represent an edge
struct Edge
{
    int source, destination, weight;
};

class Graph
{
    int V, E;
    vector<Edge> edges;

public:
    Graph(int v, int e)
    {
        V = v;
        E = e;
    }

    // Add edge
    void addEdge(int s, int d, int w)
    {
        edges.push_back({s, d, w});
    }

    // Bellman Ford Algorithm
    void BellmanFord(int source)
    {
        vector<int> dist(V, INT_MAX);

        // Distance to source is 0
        dist[source] = 0;

        // Relax all edges V-1 times
        for (int i = 1; i <= V - 1; i++)
        {
            for (int j = 0; j < E; j++)
            {
                int u = edges[j].source;
                int v = edges[j].destination;
                int w = edges[j].weight;

                if (dist[u] != INT_MAX && dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                }
            }
        }

        // Check for negative weight cycle
        for (int j = 0; j < E; j++)
        {
            int u = edges[j].source;
            int v = edges[j].destination;
            int w = edges[j].weight;

            if (dist[u] != INT_MAX && dist[u] + w < dist[v])
            {
                cout << "Graph contains negative weight cycle\n";
                return;
            }
        }

        // Print shortest distances
        cout << "\nVertex\tShortest Distance from Source\n";

        for (int i = 0; i < V; i++)
        {
            cout << i << "\t\t" << dist[i] << endl;
        }
    }
};

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V, E);

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < E; i++)
    {
        int s, d, w;
        cin >> s >> d >> w;

        g.addEdge(s, d, w);
    }

    int source;

    cout << "Enter source vertex: ";
    cin >> source;

    g.BellmanFord(source);

    return 0;
}