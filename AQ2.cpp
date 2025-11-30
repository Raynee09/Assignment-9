#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    int n;
    vector<vector<int>> adj;

    Graph(int v) : n(v), adj(v) {}

    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> dfs(int s)
    {
        vector<int> res;
        vector<int> vis(n, 0);
        stack<int> st;
        st.push(s);
        while (!st.empty())
        {
            int u = st.top();
            st.pop();
            if (vis[u]) continue;
            vis[u] = 1;
            res.push_back(u);
            for (int x : adj[u]) st.push(x);
        }
        return res;
    }
};

int main()
{
    Graph g(6);
    g.addEdge(0,1);
    g.addEdge(0,2);
    g.addEdge(1,3);
    g.addEdge(2,4);
    g.addEdge(4,5);

    vector<int> r = g.dfs(0);
    for (int x : r) cout << x << " ";
    cout << "\n";
}