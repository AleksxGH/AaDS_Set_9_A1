#include <iostream>
#include <vector>

void tqs(std::vector<std::string>& a, int l, int r, int d) {
  if (l >= r) return;

  int lt = l;
  int gt = r;

  std::string v = a[l];

  int i = l + 1;

  char vc = '0';

  while (i <= gt) {
    char c = (d >= static_cast<int>(a[i].size())) ? -1 : a[i][d];
    char vc = (d >= static_cast<int>(v.size())) ? -1 : v[d];

    if (c < vc) {
      std::swap(a[i], a[lt]);
      lt = lt + 1;
      i = i + 1;
    } else if (c > vc) {
      std::swap(a[i], a[gt]);
      gt = gt - 1;
    } else {
      i = i + 1;
    }
  }

  tqs(a, l, lt - 1, d);

  if (vc >= 0)
    tqs(a, lt, gt, d + 1);

  tqs(a, gt + 1, r, d);
}

int main() {
  int n = 0;

  std::cin >> n;
  std::vector<std::string> v;
  std::string s;

  for (int i = 0; i < n; i++) {
    std::cin >> s;
    v.push_back(s);
  }

  tqs(v, 0, v.size() - 1, 0);

  for (int i = 0; i < v.size(); i++) {
    std::cout << v[i] << std::endl;
  }
}