#include <iostream>
#include <vector>
#include <stack>
using namespace std;

bool isSafe(int v, vector<vector<int>> &graph,
            vector<int> &path, vector<bool> &visited, int pos)
{
    // Check if current vertex is adjacent to previous vertex
    if (pos > 0 && graph[path[pos - 1]][v] == 0)
        return false;

    // Check if already visited
    if (visited[v])
        return false;

    return true;
}

bool hamiltonianPath(vector<vector<int>> &graph, int V)
{
    stack<pair<vector<int>, vector<bool>>> st;

    // Try every vertex as starting point
    for (int start = 0; start < V; start++)
    {
        vector<int> path(V, -1);
        vector<bool> visited(V, false);

        path[0] = start;
        visited[start] = true;

        st.push({path, visited});

        while (!st.empty())
        {
            auto current = st.top();
            st.pop();

            vector<int> currPath = current.first;
            vector<bool> currVisited = current.second;

            int pos = 0;

            while (pos < V && currPath[pos] != -1)
                pos++;

            // If all vertices are included
            if (pos == V)
            {
                cout << "\nHamiltonian Path Exists:\n";

                for (int i = 0; i < V; i++)
                {
                    cout << currPath[i] << " ";
                }

                cout << endl;
                return true;
            }

            // Try all vertices
            for (int v = 0; v < V; v++)
            {
                if (isSafe(v, graph, currPath, currVisited, pos))
                {
                    vector<int> newPath = currPath;
                    vector<bool> newVisited = currVisited;

                    newPath[pos] = v;
                    newVisited[v] = true;

                    st.push({newPath, newVisited});
                }
            }
        }
    }

    return false;
}

int main()
{
    int V;

    cout << "Enter number of vertices: ";
    cin >> V;

    vector<vector<int>> graph(V, vector<int>(V));

    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            cin >> graph[i][j];
        }
    }

    if (!hamiltonianPath(graph, V))
    {
        cout << "\nHamiltonian Path does not exist.\n";
    }

    return 0;
}