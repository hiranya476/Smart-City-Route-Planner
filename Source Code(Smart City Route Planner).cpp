#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <limits.h>
using namespace std;

typedef pair<int, string> pii;

class Graph {
    unordered_map<string, vector<pair<string, int>>> adj;

public:
    void addEdge(string u, string v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    bool nodeExists(string node) {
        return adj.find(node) != adj.end();
    }

    void dijkstra(string start, string end) {
        unordered_map<string, int> dist;
        unordered_map<string, string> parent;

        for (auto &node : adj) {
            dist[node.first] = INT_MAX;
        }

        priority_queue<pii, vector<pii>, greater<pii>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int currDist = pq.top().first;
            string u = pq.top().second;
            pq.pop();

            for (auto &neighbor : adj[u]) {
                string v = neighbor.first;
                int weight = neighbor.second;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == INT_MAX) {
            cout << "No path exists between " << start << " and " << end << endl;
            return;
        }

        cout << "Shortest Distance: " << dist[end] << endl;

        vector<string> path;
        string temp = end;

        while (temp != start) {
            path.push_back(temp);
            temp = parent[temp];
        }
        path.push_back(start);

        cout << "Path: ";
        for (int i = path.size() - 1; i >= 0; i--) {
            cout << path[i];
            if (i != 0) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    Graph g;

    // Graph setup
    g.addEdge("A", "B", 4);
    g.addEdge("A", "C", 2);
    g.addEdge("B", "C", 5);
    g.addEdge("B", "D", 10);
    g.addEdge("C", "E", 3);
    g.addEdge("E", "D", 4);
    g.addEdge("D", "F", 11);

    string start, end;

    while (true) {
        cout << "\nEnter source (or type 'exit'): ";
        cin >> start;

        if (start == "exit") break;

        cout << "Enter destination (or type 'exit'): ";
        cin >> end;

        if (end == "exit") break;

        if (!g.nodeExists(start) || !g.nodeExists(end)) {
            cout << "Error: Invalid node name!" << endl;
            continue;
        }

        if (start == end) {
            cout << "Shortest Distance: 0\nPath: " << start << endl;
            continue;
        }

        g.dijkstra(start, end);
    }

    cout << "\nProgram exited successfully.\n";
    return 0;
}
