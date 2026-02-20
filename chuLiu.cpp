#include <algorithm>
#include <iostream>
#include <limits>
#include <stack>
#include <vector>

const int INF = std::numeric_limits<int>::max();

struct Edge {
  int src, dest, weight;
};

extern bool IsReachable(int root, std::vector<std::vector<int>>& adj) {
  int n = adj.size();
  std::vector<bool> visited(n, false);
  std::stack<int> stack;
  stack.push(root);
  visited[root] = true;
  int count = 1;

  while (!stack.empty()) {
    int u = stack.top();
    stack.pop();

    for (int v = 0; v < n; ++v) {
      if (adj[u][v] && !visited[v]) {
        visited[v] = true;
        stack.push(v);
        count++;
      }
    }
  }

  return count == n;
}

extern std::vector<std::vector<int>> BuildAdjacencyMatrix(
    std::vector<Edge>& edges, int n, int max_weight
) {
  std::vector<std::vector<int>> adj(n, std::vector<int>(n, 0));
  for (const Edge& edge : edges) {
    if (edge.weight <= max_weight) {
      adj[edge.src][edge.dest] = 1;
    }
  }
  return adj;
}

extern int FindMinMSTMaxEdge(std::vector<Edge>& edges, int n, int root) {
  if (n == 1) {
    return 0;
  }

  std::vector<int> min_in_edge(n, INF);
  for (const Edge& e : edges) {
    if (e.dest != root && e.weight < min_in_edge[e.dest]) {
      min_in_edge[e.dest] = e.weight;
    }
  }

  for (int i = 0; i < n; ++i) {
    if (i != root && min_in_edge[i] == INF) {
      return INF;
    }
  }

  int current_max = 0;
  for (int i = 0; i < n; ++i) {
    if (i != root) {
      current_max = std::max(current_max, min_in_edge[i]);
    }
  }

  std::vector<Edge> zero_edges;
  for (const Edge& edge : edges) {
    if (edge.dest != root && edge.weight == min_in_edge[edge.dest]) {
      zero_edges.push_back({edge.src, edge.dest, 0});
    }
  }

  std::vector<std::vector<int>> zero_adj = BuildAdjacencyMatrix(zero_edges, n, 0);

  if (IsReachable(root, zero_adj)) {
    return current_max;
  }

  std::vector<int> component(n, -1);
  int component_count = 0;
  for (int i = 0; i < n; ++i) {
    if (component[i] == -1) {
      std::stack<int> stack;
      stack.push(i);
      component[i] = component_count;
      while (!stack.empty()) {
        int u = stack.top();
        stack.pop();
        for (int v = 0; v < n; ++v) {
          if ((zero_adj[u][v] != 0) && component[v] == -1) {
            component[v] = component_count;
            stack.push(v);
          }
        }
      }
      component_count++;
    }
  }

  std::vector<Edge> new_edges;
  for (const Edge& e : edges) {
    if (component[e.src] != component[e.dest]) {
      new_edges.push_back({component[e.src], component[e.dest], e.weight - min_in_edge[e.dest]});
    }
  }

  int compressed_max = FindMinMSTMaxEdge(new_edges, component_count, component[root]);
  if (compressed_max == INF) {
    return INF;
  }

  return std::max(current_max, compressed_max);
}

int main() {
  int n = 0;
  std::cin >> n;

  std::vector<Edge> edges;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int weight = 0;
      std::cin >> weight;
      if (i != j) {
        edges.push_back({i, j, weight});
      }
    }
  }

  int min_max_edge = FindMinMSTMaxEdge(edges, n, 0);
  std::cout << min_max_edge << "\n";
}