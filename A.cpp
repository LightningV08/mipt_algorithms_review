// #pragma GCC optimize("O3")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")

#include <iostream>
#include <utility>
#include <vector>

using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::pair;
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

constexpr int cLim = 1e9;
struct Node {
  int x, h;
  int ch[2];
};
vector<Node> t;

void Upd(const int& v) {
  const int l = t[t[v].ch[0]].h;
  const int r = t[t[v].ch[1]].h;
  t[v].h = 1 + (l > r ? l : r);
}

int Rotate(const int& v, const int& side) {
  const int u = t[v].ch[side];
  t[v].ch[side] = t[u].ch[1 - side];
  t[u].ch[1 - side] = v;
  Upd(v);
  Upd(u);
  return u;
}

int Balance(const int& v) {
  Upd(v);
  const int diff = t[t[v].ch[1]].h - t[t[v].ch[0]].h;
  if (-1 <= diff && diff <= 1) {
    return v;
  }
  const int side = int(diff > 0);
  const int u = t[v].ch[side];
  if (t[t[u].ch[1 - side]].h > t[t[u].ch[side]].h) {
    t[v].ch[side] = Rotate(u, 1 - side);
  }
  return Rotate(v, side);
}

int Insert(const int& v, const int& x) {
  if (v == 0) {
    t.push_back({x, 1, {0, 0}});
    return (int)t.size() - 1;
  }
  if (x == t[v].x) {
    return v;
  }
  const int side = int(x > t[v].x);
  t[v].ch[side] = Insert(t[v].ch[side], x);
  return Balance(v);
}

int LowerBound(int v, const int& x) {
  int ans = -1;
  while (v != 0) {
    if (t[v].x < x) {
      v = t[v].ch[1];
    } else {
      ans = t[v].x;
      v = t[v].ch[0];
    }
  }
  return ans;
}

signed main() {
#ifndef LOCAL
  // freopen("input.txt", "r", stdin);
  // freopen("output.txt", "w", stdout);
#endif
  std::ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  int q;
  int root = 0;
  int y = 0;
  bool after_query = false;
  cin >> q;
  t.assign(1, {});
  t.reserve(q + 1);
  while (q-- != 0) {
    char c;
    int x;
    cin >> c >> x;
    if (c == '+') {
      if (after_query) {
        x = (x + y) % cLim;
      }
      root = Insert(root, x);
    } else {
      y = LowerBound(root, x);
      cout << y << '\n';
    }
    after_query = c == '?';
  }
  return 0;
}
