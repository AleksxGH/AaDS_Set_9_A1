#ifndef A1_STRINGSORTTESTER_HPP
#define A1_STRINGSORTTESTER_HPP

#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>

class StringSortTester {
private:
    static const int R = 256;

    long long compareCount = 0;

    std::string alphabet;
    int alphaSize = 0;

    struct Result {
        std::string type;
        std::string algo;
        int n = 0;
        double timeMicro = 0.0;
        long long comparisons = 0;
        int runId = 0;
    };

    std::vector<Result> results;

    void addResult(
        const std::string& type,
        const std::string& algo,
        int n,
        double t,
        int runId
    ) {
        Result r;

        r.type = type;
        r.algo = algo;
        r.n = n;
        r.timeMicro = t;
        r.comparisons = compareCount;
        r.runId = runId;

        results.push_back(r);

        std::cout
            << type << ","
            << algo << ","
            << n << ","
            << t << ","
            << compareCount << ","
            << runId
            << "\n";
    }

    int getChar(const std::string& s, int d) {
        if (d >= (int)s.size())
            return -1;

        return (unsigned char)s[d];
    }

public:
    StringSortTester(std::string alpha) {
        alphabet = alpha;
        alphaSize = (int)alphabet.size();
    }

    void reset() {
        compareCount = 0;
    }

    bool lessCmp(const std::string& a, const std::string& b) {
        int i = 0;

        while (
            i < (int)a.size() &&
            i < (int)b.size()
        ) {
            compareCount = compareCount + 1;

            if (a[i] < b[i])
                return true;

            if (a[i] > b[i])
                return false;

            i = i + 1;
        }

        compareCount = compareCount + 1;

        return a.size() < b.size();
    }

    int lcp(const std::string& a, const std::string& b) {
        int i = 0;

        while (
            i < (int)a.size() &&
            i < (int)b.size()
        ) {
            compareCount = compareCount + 1;

            if (a[i] != b[i])
                break;

            i = i + 1;
        }

        return i;
    }

    int partition(std::vector<std::string>& a, int l, int r) {
        std::string pivot = a[r];

        int i = l;
        int j = l;

        while (j < r) {
            if (lessCmp(a[j], pivot)) {
                std::swap(a[i], a[j]);
                i = i + 1;
            }

            j = j + 1;
        }

        std::swap(a[i], a[r]);

        return i;
    }

    void quickSort(std::vector<std::string>& a, int l, int r) {
        if (l >= r)
            return;

        int p = partition(a, l, r);

        quickSort(a, l, p - 1);
        quickSort(a, p + 1, r);
    }

    void merge(
        std::vector<std::string>& a,
        int l,
        int m,
        int r
    ) {
        std::vector<std::string> L(a.begin() + l, a.begin() + m + 1);
        std::vector<std::string> Rv(a.begin() + m + 1, a.begin() + r + 1);

        int i = 0;
        int j = 0;
        int k = l;

        while (i < (int)L.size() && j < (int)Rv.size()) {
            if (lessCmp(L[i], Rv[j])) {
                a[k] = L[i];
                i = i + 1;
            } else {
                a[k] = Rv[j];
                j = j + 1;
            }

            k = k + 1;
        }

        while (i < (int)L.size()) {
            a[k] = L[i];
            i = i + 1;
            k = k + 1;
        }

        while (j < (int)Rv.size()) {
            a[k] = Rv[j];
            j = j + 1;
            k = k + 1;
        }
    }

    void mergeSort(std::vector<std::string>& a, int l, int r) {
        if (l >= r)
            return;

        int m = l + (r - l) / 2;

        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);
        merge(a, l, m, r);
    }

    void tqs(std::vector<std::string>& a, int l, int r, int d) {
        if (l >= r)
            return;

        int lt = l;
        int gt = r;

        int v = getChar(a[l], d);

        int i = l + 1;

        while (i <= gt) {
            int t = getChar(a[i], d);

            compareCount = compareCount + 1;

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

        tqs(a, l, lt - 1, d);

        if (v >= 0)
            tqs(a, lt, gt, d + 1);

        tqs(a, gt + 1, r, d);
    }

    void mergeLCP(
        std::vector<std::string>& a,
        int l,
        int m,
        int r
    ) {
        std::vector<std::string> L(a.begin() + l, a.begin() + m + 1);
        std::vector<std::string> Rv(a.begin() + m + 1, a.begin() + r + 1);

        int i = 0;
        int j = 0;
        int k = l;

        while (i < (int)L.size() && j < (int)Rv.size()) {
            lcp(L[i], Rv[j]);

            if (lessCmp(L[i], Rv[j])) {
                a[k] = L[i];
                i = i + 1;
            } else {
                a[k] = Rv[j];
                j = j + 1;
            }

            k = k + 1;
        }

        while (i < (int)L.size()) {
            a[k] = L[i];
            i = i + 1;
            k = k + 1;
        }

        while (j < (int)Rv.size()) {
            a[k] = Rv[j];
            j = j + 1;
            k = k + 1;
        }
    }

    void mergeSortLCP(std::vector<std::string>& a, int l, int r) {
        if (l >= r)
            return;

        int m = l + (r - l) / 2;

        mergeSortLCP(a, l, m);
        mergeSortLCP(a, m + 1, r);
        mergeLCP(a, l, m, r);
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
            int c = getChar(a[i], d) + 1;
            count[c + 1] = count[c + 1] + 1;
            compareCount = compareCount + 1;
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

        while (i < (int)aux.size()) {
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

    void msdSwitch(std::vector<std::string>& a, int l, int r, int d) {
        if (l >= r)
            return;

        int size = r - l + 1;

        if (size < alphaSize) {
            tqs(a, l, r, d);
            return;
        }

        std::vector<int> count(R + 2, 0);
        std::vector<int> start(R + 2, 0);
        std::vector<int> current(R + 2, 0);

        std::vector<std::string> aux(size);

        int i = l;

        while (i <= r) {
            int c = getChar(a[i], d) + 1;
            count[c + 1] = count[c + 1] + 1;
            compareCount = compareCount + 1;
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

        while (i < size) {
            a[l + i] = aux[i];
            i = i + 1;
        }

        i = 1;

        while (i < R + 1) {
            int left = l + start[i];
            int right = l + start[i + 1] - 1;

            if (left < right)
                msdSwitch(a, left, right, d + 1);

            i = i + 1;
        }
    }

    void runAll(std::vector<std::string> a, int n, const std::string& type, int runId) {
        auto run = [&](auto f, const std::string& name) {
            reset();

            auto st = std::chrono::high_resolution_clock::now();

            f(a);

            auto ed = std::chrono::high_resolution_clock::now();

            double t =
                std::chrono::duration<double, std::micro>(ed - st).count();

            addResult(type, name, n, t, runId);
        };

        run([&](auto v) {
            quickSort(v, 0, (int)v.size() - 1);
        }, "QUICK");

        run([&](auto v) {
            mergeSort(v, 0, (int)v.size() - 1);
        }, "MERGE");

        run([&](auto v) {
            tqs(v, 0, (int)v.size() - 1, 0);
        }, "TQS");

        run([&](auto v) {
            mergeSortLCP(v, 0, (int)v.size() - 1);
        }, "MERGE_LCP");

        run([&](auto v) {
            msd(v, 0, (int)v.size() - 1, 0);
        }, "MSD");

        run([&](auto v) {
            msdSwitch(v, 0, (int)v.size() - 1, 0);
        }, "MSD_SWITCH");
    }
};

#endif