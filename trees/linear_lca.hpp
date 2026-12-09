//! https://codeforces.com/blog/entry/153134
//! @code
//!   vector<basic_string<int>> g(n);
//!   linear_lca llca(g);
//! @endcode
//! @time O(n + q)
//! @space O(n)
struct linear_lca {
  vector<int> tin, asc, head;
  linear_lca(const auto& g): tin(ssize(g)), asc(tin), head(tin) {
    vector<pair<int, int>> order;
    // pass-self, not deducing this: gcc bug 118291
    auto dfs = [&](auto&& dfs, int u, int p) -> void {
      tin[u] = ssize(order);
      for (int v : g[u])
        if (v != p) {
          order.emplace_back(u, v);
          dfs(dfs, v, u);
          asc[v] = bit_floor((tin[v] - 1) ^ size(order));
          head[ssize(order) & -asc[v]] = u;
        }
    };
    dfs(dfs, 0, 0);
    for (auto [u, v] : order) asc[v] |= asc[u];
  }
  int lca(int u, int v) {
    auto j = asc[u] & asc[v] & -bit_floor((tin[u] ^ tin[v]) | 1u);
    if (int k = bit_floor(asc[u] ^ j)) u = head[(tin[u] & -k) | k];
    if (int k = bit_floor(asc[v] ^ j)) v = head[(tin[v] & -k) | k];
    return tin[u] < tin[v] ? u : v;
  }
};
