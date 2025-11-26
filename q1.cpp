#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
private:
    int vertices;
    vector<vector<int>> adjMatrix;
    vector<pair<int, pair<int, int>>> edges;
    
public:
    Graph(int v) {
        vertices = v;
        adjMatrix.resize(v, vector<int>(v, 0));
    }
    
    void addEdge(int u, int v, int weight) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight;
        edges.push_back({weight, {u, v}});
    }
    
    void BFS(int start) {
        vector<bool> visited(vertices, false);
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        cout << "BFS traversal: ";
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            cout << node << " ";
            
            for (int i = 0; i < vertices; i++) {
                if (adjMatrix[node][i] != 0 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
        cout << endl;
    }
    
    void DFSUtil(int node, vector<bool>& visited) {
        visited[node] = true;
        cout << node << " ";
        
        for (int i = 0; i < vertices; i++) {
            if (adjMatrix[node][i] != 0 && !visited[i]) {
                DFSUtil(i, visited);
            }
        }
    }
    
    void DFS(int start) {
        vector<bool> visited(vertices, false);
        cout << "DFS traversal: ";
        DFSUtil(start, visited);
        cout << endl;
    }
    
    int findParent(int node, vector<int>& parent) {
        if (parent[node] == node) {
            return node;
        }
        return parent[node] = findParent(parent[node], parent);
    }
    
    void unionSets(int u, int v, vector<int>& parent, vector<int>& rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);
        
        if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        } else if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        } else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }
    }
    
    void kruskalMST() {
        sort(edges.begin(), edges.end());
        
        vector<int> parent(vertices);
        vector<int> rank(vertices, 0);
        
        for (int i = 0; i < vertices; i++) {
            parent[i] = i;
        }
        
        cout << "Kruskal's MST:" << endl;
        int totalWeight = 0;
        
        for (auto edge : edges) {
            int weight = edge.first;
            int u = edge.second.first;
            int v = edge.second.second;
            
            int rootU = findParent(u, parent);
            int rootV = findParent(v, parent);
            
            if (rootU != rootV) {
                cout << u << " - " << v << " : " << weight << endl;
                totalWeight += weight;
                unionSets(u, v, parent, rank);
            }
        }
        cout << "Total weight: " << totalWeight << endl;
    }
    
    void primMST() {
        vector<int> key(vertices, INT_MAX);
        vector<bool> inMST(vertices, false);
        vector<int> parent(vertices, -1);
        
        key[0] = 0;
        
        for (int count = 0; count < vertices - 1; count++) {
            int minKey = INT_MAX;
            int minIndex = -1;
            
            for (int v = 0; v < vertices; v++) {
                if (!inMST[v] && key[v] < minKey) {
                    minKey = key[v];
                    minIndex = v;
                }
            }
            
            inMST[minIndex] = true;
            
            for (int v = 0; v < vertices; v++) {
                if (adjMatrix[minIndex][v] != 0 && !inMST[v] && adjMatrix[minIndex][v] < key[v]) {
                    parent[v] = minIndex;
                    key[v] = adjMatrix[minIndex][v];
                }
            }
        }
        
        cout << "Prim's MST:" << endl;
        int totalWeight = 0;
        for (int i = 1; i < vertices; i++) {
            cout << parent[i] << " - " << i << " : " << adjMatrix[i][parent[i]] << endl;
            totalWeight += adjMatrix[i][parent[i]];
        }
        cout << "Total weight: " << totalWeight << endl;
    }
    
    void dijkstra(int start) {
        vector<int> dist(vertices, INT_MAX);
        vector<bool> visited(vertices, false);
        
        dist[start] = 0;
        
        for (int count = 0; count < vertices - 1; count++) {
            int minDist = INT_MAX;
            int minIndex = -1;
            
            for (int v = 0; v < vertices; v++) {
                if (!visited[v] && dist[v] < minDist) {
                    minDist = dist[v];
                    minIndex = v;
                }
            }
            
            visited[minIndex] = true;
            
            for (int v = 0; v < vertices; v++) {
                if (!visited[v] && adjMatrix[minIndex][v] != 0 && 
                    dist[minIndex] != INT_MAX && 
                    dist[minIndex] + adjMatrix[minIndex][v] < dist[v]) {
                    dist[v] = dist[minIndex] + adjMatrix[minIndex][v];
                }
            }
        }
        
        cout << "Dijkstra's shortest path from vertex " << start << ":" << endl;
        for (int i = 0; i < vertices; i++) {
            cout << "Vertex " << i << " : ";
            if (dist[i] == INT_MAX) {
                cout << "Infinity" << endl;
            } else {
                cout << dist[i] << endl;
            }
        }
    }
};

int main() {
    int vertices, edges;
    cout << "Enter number of vertices: ";
    cin >> vertices;
    
    Graph g(vertices);
    
    cout << "Enter number of edges: ";
    cin >> edges;
    
    cout << "Enter edges (u v weight):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v, weight;
        cin >> u >> v >> weight;
        g.addEdge(u, v, weight);
    }
    
    int choice, start;
    
    while (true) {
        cout << "\n1. BFS" << endl;
        cout << "2. DFS" << endl;
        cout << "3. Kruskal's MST" << endl;
        cout << "4. Prim's MST" << endl;
        cout << "5. Dijkstra's shortest path" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Enter starting vertex: ";
                cin >> start;
                g.BFS(start);
                break;
                
            case 2:
                cout << "Enter starting vertex: ";
                cin >> start;
                g.DFS(start);
                break;
                
            case 3:
                g.kruskalMST();
                break;
                
            case 4:
                g.primMST();
                break;
                
            case 5:
                cout << "Enter starting vertex: ";
                cin >> start;
                g.dijkstra(start);
                break;
                
            case 6:
                return 0;
                
            default:
                cout << "Invalid choice" << endl;
        }
    }
    
    return 0;
}