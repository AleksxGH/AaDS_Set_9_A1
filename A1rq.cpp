#include <iostream>
#include <vector>

const int R = 256;
const int SWITCH_SIZE = 74;

int getChar(const std::string& s, int d) {
  if (d >= static_cast<int>(s.size()))
    return -1;

  return static_cast<unsigned char>(s[d]);
}

void stringQuickSort(std::vector<std::string>& a, int l, int r, int d) {
  if (l >= r)
    return;

  int lt = l;
  int gt = r;

  int v = getChar(a[l], d);

  int i = l + 1;

  while (i <= gt) {
    int t = getChar(a[i], d);

    if (t < v) {
      std::swap(a[lt], a[i]);

      lt = lt + 1;
      i = i + 1;
    }
    else if (t > v) {
      std::swap(a[i], a[gt]);

      gt = gt - 1;
    }
    else {
      i = i + 1;
    }
  }

  stringQuickSort(a, l, lt - 1, d);

  if (v >= 0)
    stringQuickSort(a, lt, gt, d + 1);

  stringQuickSort(a, gt + 1, r, d);
}

void msdQuick(std::vector<std::string>& a, int l, int r, int d) {
  if (l >= r)
    return;

  if (r - l + 1 < SWITCH_SIZE) {
    stringQuickSort(a, l, r, d);
    return;
  }

  std::vector<int> count(R + 2, 0);
  std::vector<int> start(R + 2, 0);
  std::vector<int> current(R + 2, 0);

  std::vector<std::string> aux(r - l + 1);

  int i = l;

  while (i <= r) {
    int c = getChar(a[i], d) + 1;

    count[c + 1] = count[c + 1] + 1;

    i = i + 1;
  }

  i = 0;

  while (i < R + 1) {
    count[i + 1] = count[i + 1] + count[i];

    i = i + 1;
  }

  i = 0;

  while (i < R + 2) {
    start[i] = count[i];
    current[i] = count[i];

    i = i + 1;
  }

  i = l;

  while (i <= r) {
    int c = getChar(a[i], d) + 1;

    aux[current[c]] = a[i];

    current[c] = current[c] + 1;

    i = i + 1;
  }

  i = 0;

  while (i < static_cast<int>(aux.size())) {
    a[l + i] = aux[i];

    i = i + 1;
  }

  i = 1;

  while (i < R + 1) {
    int left = l + start[i];
    int right = l + start[i + 1] - 1;

    if (left < right)
      msdQuick(a, left, right, d + 1);

    i = i + 1;
  }
}

int main() {
  int n = 0;

  std::cin >> n;

  std::vector<std::string> v;

  std::string s;

  int i = 0;

  while (i < n) {
    std::cin >> s;

    v.push_back(s);

    i = i + 1;
  }

  if (n > 0)
    msdQuick(v, 0, n - 1, 0);

  i = 0;

  while (i < static_cast<int>(v.size())) {
    std::cout << v[i] << "\n";

    i = i + 1;
  }
}