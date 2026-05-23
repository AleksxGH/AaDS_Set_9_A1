#include <iostream>
#include <vector>

const int R = 256;

int getChar(const std::string& s, int d) {
  if (d >= static_cast<int>(s.size()))
    return 0;

  return static_cast<unsigned char>(s[d]) + 1;
}

void msd(std::vector<std::string>& a, int l, int r, int d) {
  if (l >= r)
    return;

  std::vector<int> count(R + 2, 0);
  std::vector<int> start(R + 2, 0);
  std::vector<int> current(R + 2, 0);

  std::vector<std::string> aux(r - l + 1);

  int i = l;

  while (i <= r) {
    int c = getChar(a[i], d);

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
    int c = getChar(a[i], d);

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
      msd(a, left, right, d + 1);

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
    msd(v, 0, n - 1, 0);

  i = 0;

  while (i < static_cast<int>(v.size())) {
    std::cout << v[i] << "\n";

    i = i + 1;
  }
}