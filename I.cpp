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

struct Node {
  Ll x;
  int h, cnt, cnt_sum, delta, delta_sum;
  int ch[2];
};
vector<Node> t;

void Upd(const int& v) {
  const int l = t[v].ch[0];
  const int r = t[v].ch[1];
  const int lh = t[l].h;
  const int rh = t[r].h;
  t[v].h = 1 + (lh > rh ? lh : rh);
  t[v].cnt_sum = t[l].cnt_sum + t[v].cnt + t[r].cnt_sum;
  t[v].delta_sum = t[l].delta_sum + t[v].delta + t[r].delta_sum;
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

int Change(const int& v, const Ll& x, const int& cnt, const int& delta) {
  if (v == 0) {
    t.push_back({x, 1, cnt, cnt, delta, delta, {0, 0}});
    return (int)t.size() - 1;
  }
  if (x == t[v].x) {
    t[v].cnt += cnt;
    t[v].delta += delta;
    Upd(v);
    return v;
  }
  const int side = int(x > t[v].x);
  t[v].ch[side] = Change(t[v].ch[side], x, cnt, delta);
  return Balance(v);
}

Pii Prefix(int v, const Ll& x) {
  int cnt = 0;
  int delta = 0;
  while (v != 0) {
    if (x < t[v].x) {
      v = t[v].ch[0];
    } else {
      const int l = t[v].ch[0];
      cnt += t[l].cnt_sum + t[v].cnt;
      delta += t[l].delta_sum + t[v].delta;
      v = t[v].ch[1];
    }
  }
  return {cnt, delta};
}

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
  vector<Ll> score(n + 1);
  vector<Ll> coins(n + 1);
  vector<int> seen(n + 1);
  t.assign(1, {});
  t.reserve(q + 2);
  int root = Change(0, 0, n, 0);
  while (q-- != 0) {
    int id;
    int p;
    cin >> id >> p;
    if (p == 0) {
      continue;
    }
    const auto before = Prefix(root, score[id]);
    const int sign = p > 0 ? 1 : -1;
    root = Change(root, score[id], -1, sign);
    score[id] += p;
    root = Change(root, score[id], 1, -sign);
    const auto after = Prefix(root, score[id]);
    const int rank_delta = before.first - after.first;
    coins[id] += before.second - seen[id];
    coins[id] += rank_delta < 0 ? -rank_delta : rank_delta;
    seen[id] = after.second;
  }
  for (int i = 1; i <= n; ++i) {
    cout << coins[i] + Prefix(root, score[i]).second - seen[i] << '\n';
  }
  return 0;
}
