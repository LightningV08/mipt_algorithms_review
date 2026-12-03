// #pragma GCC optimize("O3")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")

#include <algorithm>
#include <iostream>
#include <vector>

using std::__lg;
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

constexpr int cLogn = 17;
int n;
vector<int> a;
vector<vector<Pii>> mn;

Pii Comb(const Pii& f, const Pii& s) {
  Pii ans = {n, n};
  for (const int& x : {f.first, f.second, s.first, s.second}) {
    if (x == ans.first || x == ans.second) {
      continue;
    }
    if (a[x] < a[ans.first]) {
      ans.second = ans.first, ans.first = x;
    } else if (a[x] < a[ans.second]) {
      ans.second = x;
    }
  }
  return ans;
}

int Rmq(const int& l, const int& r) {
  if (r - l < 2) {
    return cInf;
  }
  const int t = __lg(r - l);
  return a[Comb(mn[t][l], mn[t][r - (1 << t)]).second];
}

signed main() {
#ifndef LOCAL
  // freopen("input.txt", "r", stdin);
  // freopen("output.txt", "w", stdout);
#endif
  std::ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  int q;
  cin >> n >> q;
  a.assign(n + 1, cInf);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }
  mn.assign(cLogn, vector<Pii>(n, {n, n}));
  for (int i = 0; i < n; ++i) {
    mn[0][i] = {i, n};
  }
  for (int l = 0; l < cLogn - 1; ++l) {
    for (int i = 0; i + (2 << l) <= n; ++i) {
      mn[l + 1][i] = Comb(mn[l][i], mn[l][i + (1 << l)]);
    }
  }
  while (q-- != 0) {
    int l;
    int r;
    cin >> l >> r;
    cout << Rmq(l - 1, r) << '\n';
  }
  return 0;
}
