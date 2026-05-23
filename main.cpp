#include <vector>
#include <string>

#include "StringGenerator.hpp"
#include "StringSortTester.hpp"

int main() {
    StringGenerator generator(10, 200);

    std::string alphabet =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
        "!@#%:;^&*()-.";

    StringSortTester tester(alphabet);

    std::vector<std::string> randomArray =
        generator.generateRandomArray(3000);

    std::vector<std::string> reversedArray =
        generator.generateReversedSortedArray(3000);

    std::vector<std::string> almostArray =
        generator.generateAlmostSortedArray(3000, 50);

    std::cout
        << "type,algorithm,n,time_microseconds,comparisons,run_id\n";

    int runId = 0;

    while (runId < 5) {
        int n = 100;

        while (n <= 3000) {
            std::vector<std::string> current;

            current.assign(randomArray.begin(), randomArray.begin() + n);
            tester.runAll(current, n, "RANDOM", runId);

            current.assign(reversedArray.begin(), reversedArray.begin() + n);
            tester.runAll(current, n, "REVERSED", runId);

            current.assign(almostArray.begin(), almostArray.begin() + n);
            tester.runAll(current, n, "ALMOST", runId);

            n = n + 100;
        }

        runId = runId + 1;
    }

    return 0;
}