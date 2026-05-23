#ifndef A1_STRINGGENERATOR_HPP
#define A1_STRINGGENERATOR_HPP

#include <vector>
#include <string>
#include <random>
#include <algorithm>

class StringGenerator {
private:
    std::vector<char> alphabet;
    std::mt19937 gen;

    int minLen;
    int maxLen;

    std::uniform_int_distribution<int> lenDist;
    std::uniform_int_distribution<int> charDist;

    std::string generateRandomString() {
        int len;
        len = lenDist(gen);

        std::string s;
        s.reserve(len);

        int i;
        i = 0;

        while (i < len) {
            int idx;
            idx = charDist(gen);

            s.push_back(alphabet[idx]);

            i = i + 1;
        }

        return s;
    }

    void swapRandomPairs(std::vector<std::string>& arr, int swaps) {
        int i;
        i = 0;

        std::uniform_int_distribution<int> posDist(0, (int)arr.size() - 1);

        while (i < swaps) {
            int a;
            int b;

            a = posDist(gen);
            b = posDist(gen);

            std::string tmp;
            tmp = arr[a];
            arr[a] = arr[b];
            arr[b] = tmp;

            i = i + 1;
        }
    }

public:
    StringGenerator(int minLen, int maxLen, unsigned int seed = std::random_device{}()) {
        this->minLen = minLen;
        this->maxLen = maxLen;

        gen = std::mt19937(seed);

        lenDist = std::uniform_int_distribution<int>(minLen, maxLen);
        charDist = std::uniform_int_distribution<int>(0, 73);

        std::string chars =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789"
            "!@#%:;^&*()-.";

        int i;
        i = 0;

        while (i < (int)chars.size()) {
            alphabet.push_back(chars[i]);
            i = i + 1;
        }
    }

    std::vector<std::string> generateRandomArray(int n) {
        std::vector<std::string> arr;

        int i;
        i = 0;

        while (i < n) {
            arr.push_back(generateRandomString());
            i = i + 1;
        }

        return arr;
    }

    std::vector<std::string> generateSortedArray(int n) {
        std::vector<std::string> arr;

        arr = generateRandomArray(n);

        std::sort(arr.begin(), arr.end());

        return arr;
    }

    std::vector<std::string> generateReversedSortedArray(int n) {
        std::vector<std::string> arr;

        arr = generateSortedArray(n);
        std::reverse(arr.begin(), arr.end());

        return arr;
    }

    std::vector<std::string> generateAlmostSortedArray(int n, int swaps = 10) {
        std::vector<std::string> arr;

        arr = generateSortedArray(n);
        swapRandomPairs(arr, swaps);

        return arr;
    }
};

#endif