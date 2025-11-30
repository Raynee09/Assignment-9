#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    int n;
    vector<vector<pair<int,int>>> adj;
    vector<tuple<int,int,int>> edges;

    Graph(int v) : n(v), adj(v) {}

    void addEdge(int u, int v, int w)
    {
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
        edges.push_back({w,u,v});
    }

    int prim()
    {
        vector<int> key(n, INT_MAX), vis(n, 0);
        key[0] = 0;
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        pq.push({0,0});
        int sum = 0;
        while (!pq.empty())
        {
            auto p = pq.top();
            pq.pop();
            int u = p.second;
            if (vis[u]) continue;
            vis[u] = 1;
            sum += p.first;
            for (auto& e : adj[u])
            {
                int v = e.first;
                int w = e.second;
                if (!vis[v] && w < key[v])
                {
                    key[v] = w;
                    pq.push({w,v});
                }
            }
        }
        return sum;
    }

    int find(int x, vector<int>& parent)
    {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x], parent);
    }

    void unite(int a, int b, vector<int>& parent, vector<int>& rank)
    {
        a = find(a, parent);
        b = find(b, parent);
        if (a != b)
        {
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) rank[a]++;
        }
    }

    int kruskal()
    {
        sort(edges.begin(), edges.end());
        vector<int> parent(n), rank(n,0);
        for (int i = 0; i < n; i++) parent[i] = i;
        int sum = 0;
        for (auto& e : edges)
        {
            int w, u, v;
            tie(w,u,v) = e;
            if (find(u,parent) != find(v,parent))
            {
                unite(u,v,parent,rank);
                sum += w;
            }
        }
        return sum;
    }
};

int main()
{
    Graph g(4);
    g.addEdge(0,1,1);
    g.addEdge(0,2,4);
    g.addEdge(1,2,2);
    g.addEdge(1,3,6);

    cout << g.prim() << "\n";
    cout << g.kruskal() << "\n";
}