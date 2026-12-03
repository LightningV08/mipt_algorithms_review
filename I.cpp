// #pragma GCC optimize("O3")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")

#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::pair;
using std::sort;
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

vector<int> t;

int Get(const int& v, const int& tl, const int& tr, const int& l,
        const int& r) {
  if (tl > r || tr < l) {
    return 0;
  }
  if (l <= tl && tr <= r) {
    return t[v];
  }
  const int tm = (tl + tr) >> 1;
  return Get(v << 1, tl, tm, l, r) + Get((v << 1) + 1, tm + 1, tr, l, r);
}

void Upd(const int& v, const int& tl, const int& tr, const int& pos) {
  if (tl == tr) {
    ++t[v];
  } else {
    const int tm = (tl + tr) >> 1;
    if (pos <= tm) {
      Upd(v << 1, tl, tm, pos);
    } else {
      Upd((v << 1) + 1, tm + 1, tr, pos);
    }
    t[v] = t[v << 1] + t[(v << 1) + 1];
  }
}

struct Event {
  int type, x, y1, y2, i;

  bool operator<(const Event& b) const {
    if (x == b.x) {
      if (type == b.type) {
        return y1 < b.y1;
      }
      return type < b.type;
    }
    return x < b.x;
  }
};

signed main() {
#ifndef LOCAL
  // freopen("input.txt", "r", stdin);
  // freopen("output.txt", "w", stdout);
#endif
  std::ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  int q;
  cin >> n >> q;
  vector<Event> events;
  for (int i = 1; i <= n; ++i) {
    int x;
    cin >> x;
    events.push_back({0, i, x, x, 0});
  }
  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    int x;
    int y;
    cin >> l >> r >> x >> y;
    events.push_back({-1, l, x, y, i});
    events.push_back({1, r, x, y, i});
  }
  sort(events.begin(), events.end());
  t.assign((n + 1) << 2, 0);
  vector<int> ans(q);
  for (const Event& e : events) {
    if (e.type == 0) {
      Upd(1, 1, n, e.y1);
    } else {
      ans[e.i] += e.type * Get(1, 1, n, e.y1, e.y2);
    }
  }
  for (const int& x : ans) {
    cout << x << '\n';
  }
  return 0;
}
