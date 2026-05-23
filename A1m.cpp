#include <iostream>
#include <vector>

bool lessCmp(const std::string &a, const std::string &b) {
  int i = 0;

  while (i < static_cast<int>(a.size()) &&
         i < static_cast<int>(b.size())) {
    if (a[i] < b[i]) return true;
    if (a[i] > b[i]) return false;

    i = i + 1;
  }
  return a.size() < b.size();
}

int lcp(const std::string &a, const std::string &b) {
  int i = 0;

  while (i < static_cast<int>(a.size()) &&
         i < static_cast<int>(b.size())) {
    if (a[i] != b[i]) break;
    i = i + 1;
  }

  return i;
}

void mergeLCP(std::vector<std::string> &a, int l, int m, int r) {
  std::vector<std::string> L(a.begin() + l, a.begin() + m + 1);
  std::vector<std::string> R(a.begin() + m + 1, a.begin() + r + 1);

  int i = 0;
  int j = 0;
  int k = l;

  while (i < static_cast<int>(L.size()) &&
         j < static_cast<int>(R.size())) {
    lcp(L[i], R[j]);

    if (lessCmp(L[i], R[j])) {
      a[k] = L[i];
      i = i + 1;
    } else {
      a[k] = R[j];
      j = j + 1;
    }

    k = k + 1;
  }

  while (i < static_cast<int>(L.size())) {
    a[k] = L[i];
    i = i + 1;
    k = k + 1;
  }

  while (j < static_cast<int>(R.size())) {
    a[k] = R[j];
    j = j + 1;
    k = k + 1;
  }
}

void mergeSortLCP(std::vector<std::string> &a, int l, int r) {
  if (l >= r) return;

  int m = l + (r - l) / 2;

  mergeSortLCP(a, l, m);
  mergeSortLCP(a, m + 1, r);
  mergeLCP(a, l, m, r);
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

  mergeSortLCP(v, 0, v.size() - 1);

  for (int i = 0; i < v.size(); i++) {
    std::cout << v[i] << std::endl;
  }
}