// #pragma GCC optimize("O3")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")

#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::istream;
using std::lower_bound;
using std::ostream;
using std::pair;
using std::sort;
using std::unique;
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

struct Event {
  int y1, y2, x, type;

  bool operator<(const Event& b) const {
    if (x == b.x) {
      return type > b.type;
    }
    return x < b.x;
  }
};

struct Segtree {
  vector<int> p, y;
  vector<Ll> t;

  explicit Segtree(const vector<int>& a)
      : p(a.size() << 2), y(a), t(a.size() << 2) {}

  void Upd(const int& v, const int& tl, const int& tr, const int& l,
           const int& r, const int& x) {
    if (tr < l || tl > r) {
      return;
    }
    if (l <= tl && tr <= r) {
      p[v] += x;
    } else {
      const int tm = (tl + tr) >> 1;
      Upd(v << 1, tl, tm, l, r, x);
      Upd((v << 1) + 1, tm + 1, tr, l, r, x);
    }
    if (p[v] != 0) {
      t[v] = (Ll)y[tr + 1] - y[tl];
    } else if (tl == tr) {
      t[v] = 0;
    } else {
      t[v] = t[v << 1] + t[(v << 1) + 1];
    }
  }

  void Upd(const int& l, const int& r, const int& x) {
    Upd(1, 0, (int)y.size() - 2, l, r, x);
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
  cin >> n;
  vector<Event> events;
  vector<int> y;
  for (int i = 0; i < n; ++i) {
    int x1;
    int y1;
    int x2;
    int y2;
    cin >> x1 >> y1 >> x2 >> y2;
    if (x1 == x2 || y1 == y2) {
      continue;
    }
    events.push_back({y1, y2, x1, 1});
    events.push_back({y1, y2, x2, -1});
    y.push_back(y1), y.push_back(y2);
  }
  if (events.empty()) {
    cout << "0\n";
    return 0;
  }
  sort(y.begin(), y.end());
  y.erase(unique(y.begin(), y.end()), y.end());
  sort(events.begin(), events.end());
  Segtree st(y);
  Ll ans = 0;
  int last = events[0].x;
  for (const Event& e : events) {
    ans += st.t[1] * (e.x - last);
    st.Upd(int(lower_bound(y.begin(), y.end(), e.y1) - y.begin()),
           int(lower_bound(y.begin(), y.end(), e.y2) - y.begin()) - 1, e.type);
    last = e.x;
  }
  cout << ans << '\n';
  return 0;
}
