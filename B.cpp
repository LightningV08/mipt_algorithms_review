// #pragma GCC optimize("O3")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")

#include <iostream>
#include <string>
#include <utility>
#include <vector>

using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::pair;
using std::string;
using std::vector;
using Ll = long long;
using Db = long double;
using Ld = long double;
using Ull = unsigned long long;
using Uint = unsigned int;
using Pii = pair<int, int>;
[[maybe_unused]] constexpr int cInf = 1e9 + 7;
[[maybe_unused]] constexpr Ll cInf2 = 1e18;
[[maybe_unused]] constexpr Db cEps = 1e-7;

[[maybe_unused]] static istream& operator>>(istream& is, __int128& a) {
  long long b;
  is >> b;
  a = b;
  return is;
}

[[maybe_unused]] static ostream& operator<<(ostream& os, const __int128& a) {
  return os << (long long)a;
}

struct Node {
  int x, sz, p;
  int ch[2];
};
vector<Node> t;
vector<int> free_nodes;
int root;

void Upd(const int& v) { t[v].sz = 1 + t[t[v].ch[0]].sz + t[t[v].ch[1]].sz; }

void Rotate(const int& v) {
  const int p = t[v].p;
  const int g = t[p].p;
  const int side = int(t[p].ch[1] == v);
  const int mid = t[v].ch[1 - side];
  if (g != 0) {
    t[g].ch[int(t[g].ch[1] == p)] = v;
  }
  t[p].ch[side] = mid;
  if (mid != 0) {
    t[mid].p = p;
  }
  t[v].ch[1 - side] = p;
  t[v].p = g;
  t[p].p = v;
  Upd(p);
  Upd(v);
}

void Splay(const int& v) {
  while (t[v].p != 0) {
    const int p = t[v].p;
    const int g = t[p].p;
    if (g != 0) {
      if ((t[p].ch[0] == v) == (t[g].ch[0] == p)) {
        Rotate(p);
      } else {
        Rotate(v);
      }
    }
    Rotate(v);
  }
  root = v;
}

bool Exists(const int& x) {
  int v = root;
  int p = 0;
  while (v != 0 && t[v].x != x) {
    p = v;
    v = t[v].ch[int(x > t[v].x)];
  }
  Splay(v == 0 ? p : v);
  return v != 0;
}

void Insert(const int& x) {
  if (Exists(x)) {
    return;
  }
  int u = (int)t.size();
  if (free_nodes.empty()) {
    t.push_back({});
  } else {
    u = free_nodes.back();
    free_nodes.pop_back();
  }
  t[u] = {x, 1, 0, {0, 0}};
  if (root != 0) {
    const int side = int(x > t[root].x);
    const int v = t[root].ch[side];
    t[u].ch[side] = v;
    if (v != 0) {
      t[v].p = u;
    }
    t[u].ch[1 - side] = root;
    t[root].ch[side] = 0;
    t[root].p = u;
    Upd(root);
    Upd(u);
  }
  root = u;
}

void Erase(const int& x) {
  if (!Exists(x)) {
    return;
  }
  const int l = t[root].ch[0];
  const int r = t[root].ch[1];
  free_nodes.push_back(root);
  if (r != 0) {
    t[r].p = 0;
  }
  if (l == 0) {
    root = r;
    return;
  }
  t[l].p = 0;
  int v = l;
  while (t[v].ch[1] != 0) {
    v = t[v].ch[1];
  }
  Splay(v);
  t[v].ch[1] = r;
  if (r != 0) {
    t[r].p = v;
  }
  Upd(v);
}

int Neighbor(const int& x, const int& side) {
  int v = root;
  int p = 0;
  int ans = 0;
  while (v != 0) {
    p = v;
    if (side == 1 ? t[v].x > x : t[v].x < x) {
      ans = v;
      v = t[v].ch[1 - side];
    } else {
      v = t[v].ch[side];
    }
  }
  Splay(p);
  return ans;
}

int Kth(int k) {
  if (k < 0 || k >= t[root].sz) {
    return 0;
  }
  int v = root;
  while (v != 0) {
    const int l = t[v].ch[0];
    const int sz = t[l].sz;
    if (k == sz) {
      Splay(v);
      return v;
    }
    if (k < sz) {
      v = l;
    } else {
      k -= sz + 1;
      v = t[v].ch[1];
    }
  }
  return 0;
}

void PrintAnswer(const int& v) {
  if (v == 0) {
    cout << "none\n";
  } else {
    cout << t[v].x << '\n';
  }
}

signed main() {
#ifndef LOCAL
  // freopen("input.txt", "r", stdin);
  // freopen("output.txt", "w", stdout);
#endif
  std::ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  t.assign(1, {});
  free_nodes.clear();
  root = 0;
  string c;
  int x;
  while (cin >> c >> x) {
    if (c == "insert") {
      Insert(x);
    } else if (c == "delete") {
      Erase(x);
    } else if (c == "exists") {
      cout << (Exists(x) ? "true\n" : "false\n");
    } else if (c == "next") {
      PrintAnswer(Neighbor(x, 1));
    } else if (c == "prev") {
      PrintAnswer(Neighbor(x, 0));
    } else {
      PrintAnswer(Kth(x));
    }
  }
  return 0;
}
