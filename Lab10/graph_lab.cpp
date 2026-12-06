
#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <stack>
using namespace std;

// BFS: shortest distance in an unweighted graph
vector<int> BFS(const vector<vector<int>>& adj, int src) {
    vector<int> dist(adj.size(), -1);
    queue<int> q;

    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

// Recursive DFS
void recursiveDFS(int u, const vector<vector<int>>& adj,
                  vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";

    for (int v : adj[u]) {
        if (!visited[v])
            recursiveDFS(v, adj, visited);
    }
}

// Iterative DFS
void iterativeDFS(int start, const vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);
    stack<int> st;

    st.push(start);

    while (!st.empty()) {
        int u = st.top();
        st.pop();

        if (visited[u])
            continue;

        visited[u] = true;
        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v])
                st.push(v);
        }
    }
}

// Count connected components
int countComponents(const vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);
    int count = 0;

    for (int i = 0; i < adj.size(); i++) {
        if (!visited[i]) {
            count++;
            recursiveDFS(i, adj, visited);
        }
    }

    return count;
}

// Directed cycle detection using DFS colouring
// 0 = White (unvisited), 1 = Grey (currently visiting),
// 2 = Black (finished)
bool hasCycle(int u, const vector<vector<int>>& adj,
              vector<int>& color) {
    color[u] = 1;

    for (int v : adj[u]) {
        if (color[v] == 1)
            return true;

        if (color[v] == 0 && hasCycle(v, adj, color))
            return true;
    }

    color[u] = 2;
    return false;
}

bool detectCycle(const vector<vector<int>>& adj) {
    vector<int> color(adj.size(), 0);

    for (int i = 0; i < adj.size(); i++) {
        if (color[i] == 0 && hasCycle(i, adj, color))
            return true;
    }

    return false;
}

int main() {
    cout << "========== LAB 10 ==========\n";
    cout << "GRAPHS: BFS AND DFS\n\n";

    // Read undirected graph from file
    ifstream file("graph.txt");

    if (!file) {
        cout << "Error: graph.txt file not found!\n";
        return 1;
    }

    int n, m;
    file >> n >> m;

    vector<vector<int>> adj(n);
    vector<vector<int>> matrix(n, vector<int>(n, 0));

    for (int i = 0; i < m; i++) {
        int u, v;
        file >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);

        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    // Read directed graph for cycle detection
    int d;
    file >> d;

    vector<vector<int>> directed(d);

    int directedEdges;
    file >> directedEdges;

    for (int i = 0; i < directedEdges; i++) {
        int u, v;
        file >> u >> v;
        directed[u].push_back(v);
    }

    file.close();

    // Task 1: Graph representations
    cout << "TASK 1: GRAPH REPRESENTATIONS\n";

    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        for (int v : adj[i])
            cout << v << " ";
        cout << endl;
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }

    // Approximate memory comparison
    size_t listMemory =
        n * sizeof(vector<int>) + 2 * m * sizeof(int);

    size_t matrixMemory =
        n * n * sizeof(int);

    cout << "\nApproximate Memory Usage:\n";
    cout << "Adjacency List: " << listMemory << " bytes\n";
    cout << "Adjacency Matrix: " << matrixMemory << " bytes\n";

    // Task 2: BFS
    cout << "\nTASK 2: BREADTH FIRST SEARCH\n";

    vector<int> dist = BFS(adj, 0);

    cout << "Distances from vertex 0:\n";

    for (int i = 0; i < n; i++) {
        cout << "Vertex " << i << ": ";

        if (dist[i] == -1)
            cout << "Unreachable\n";
        else
            cout << dist[i] << " roads\n";
    }

    // Recursive DFS
    cout << "\nRecursive DFS:\n";

    vector<bool> visited(n, false);
    recursiveDFS(0, adj, visited);

    // Iterative DFS
    cout << "\n\nIterative DFS:\n";
    iterativeDFS(0, adj);

    // Task 3: Connected components
    cout << "\n\nTASK 3: CONNECTED COMPONENTS\n";

    cout << "Number of components: "
         << countComponents(adj) << endl;

    // Task 4: Directed cycle detection
    cout << "\nTASK 4: DIRECTED CYCLE DETECTION\n";

    if (detectCycle(directed))
        cout << "Cycle detected!\n";
    else
        cout << "No cycle found.\n";

    cout << "\n";

    return 0;
}
