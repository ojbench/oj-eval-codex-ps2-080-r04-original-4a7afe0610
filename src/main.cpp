#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u;
    int v;
};

struct BlockDSU {
    vector<int> parent;
    vector<int> parity;

    explicit BlockDSU(int n) : parent(n), parity(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    pair<int, int> find(int x) {
        if (parent[x] == x) return {x, 0};
        auto [root, p] = find(parent[x]);
        parent[x] = root;
        parity[x] ^= p;
        return {parent[x], parity[x]};
    }

    bool add_edge(int a, int b) {
        auto [ra, pa] = find(a);
        auto [rb, pb] = find(b);
        if (ra == rb) return (pa ^ pb) == 1;
        parent[ra] = rb;
        parity[ra] = pa ^ pb ^ 1;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    vector<vector<pair<int, int>>> graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        edges[i] = {x, y};
        graph[x].push_back({y, i});
        graph[y].push_back({x, i});
    }

    vector<int> disc(n + 1, 0), low(n + 1, 0), parentVertex(n + 1, -1), parentEdge(n + 1, -1), iterIndex(n + 1, 0);
    vector<int> edgeStack;
    vector<int> componentVertices;
    vector<int> indexInComponent(n + 1, -1);
    vector<char> canInvite(n + 1, 0);
    vector<int> seenVertex(n + 1, 0);
    int timer = 0;
    int stamp = 0;

    auto process_component = [&](int stopEdge) {
        ++stamp;
        componentVertices.clear();
        vector<int> componentEdges;
        while (!edgeStack.empty()) {
            int eid = edgeStack.back();
            edgeStack.pop_back();
            componentEdges.push_back(eid);
            int a = edges[eid].u;
            int b = edges[eid].v;
            if (seenVertex[a] != stamp) {
                seenVertex[a] = stamp;
                componentVertices.push_back(a);
            }
            if (seenVertex[b] != stamp) {
                seenVertex[b] = stamp;
                componentVertices.push_back(b);
            }
            if (eid == stopEdge) break;
        }

        int k = static_cast<int>(componentVertices.size());
        for (int i = 0; i < k; ++i) indexInComponent[componentVertices[i]] = i;

        BlockDSU dsu(k);
        bool bipartite = true;
        for (int eid : componentEdges) {
            int a = indexInComponent[edges[eid].u];
            int b = indexInComponent[edges[eid].v];
            if (!dsu.add_edge(a, b)) {
                bipartite = false;
                break;
            }
        }

        if (!bipartite) {
            for (int v : componentVertices) canInvite[v] = 1;
        }
        for (int v : componentVertices) indexInComponent[v] = -1;
    };

    vector<int> dfsStack;
    for (int root = 1; root <= n; ++root) {
        if (disc[root] != 0) continue;
        dfsStack.push_back(root);
        parentVertex[root] = -1;
        parentEdge[root] = -1;
        while (!dfsStack.empty()) {
            int v = dfsStack.back();
            if (disc[v] == 0) disc[v] = low[v] = ++timer;

            if (iterIndex[v] < static_cast<int>(graph[v].size())) {
                auto [to, eid] = graph[v][iterIndex[v]++];
                if (eid == parentEdge[v]) continue;
                if (disc[to] == 0) {
                    parentVertex[to] = v;
                    parentEdge[to] = eid;
                    edgeStack.push_back(eid);
                    dfsStack.push_back(to);
                } else if (disc[to] < disc[v]) {
                    edgeStack.push_back(eid);
                    low[v] = min(low[v], disc[to]);
                }
            } else {
                dfsStack.pop_back();
                int p = parentVertex[v];
                if (p != -1) {
                    low[p] = min(low[p], low[v]);
                    if (low[v] >= disc[p]) {
                        process_component(parentEdge[v]);
                    }
                }
            }
        }
    }

    int answer = 0;
    for (int v = 1; v <= n; ++v) answer += (canInvite[v] == 0);
    cout << answer << '\n';
    return 0;
}
