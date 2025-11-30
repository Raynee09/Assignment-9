#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    int n;
    vector<vector<pair<int,int>>> adj;

    Graph(int v) : n(v), adj(v) {}

    void addEdge(int u, int v, int w)
    {
        adj[u].push_back({v,w});
    }

    vector<long long> dijkstra(int s)
    {
        const long long INF = 1e18;
        vector<long long> dist(n, INF);
        dist[s] = 0;
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
        pq.push({0,s});
        while (!pq.empty())
        {
            auto p = pq.top();
            pq.pop();
            long long d = p.first;
            int u = p.second;
            if (d != dist[u]) continue;
            for (auto& e : adj[u])
            {
                int v = e.first;
                long long w = e.second;
                if (dist[v] > d + w)
                {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    }
};

int main()
{
    Graph g(4);
    g.addEdge(2,1,1);
    g.addEdge(2,3,1);
    g.addEdge(3,0,1);

    vector<long long> d = g.dijkstra(2);
    for (long long x : d)
    {
        if (x >= 1e18) cout << "INF ";
        else cout << x << " ";
    }
    cout << "\n";
}