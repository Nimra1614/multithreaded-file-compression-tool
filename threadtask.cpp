#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip> // for setprecision

// Compute partial sum of squares on the range [start, end)
void sumOfSquares(const int* arr, long long* outResult, size_t start, size_t end) {
    long long sum = 0;
    for (size_t i = start; i < end; ++i) {
        long long v = arr[i];
        sum += v * v;
    }
    *outResult = sum;
}

int main() {
    // Adjust SIZE if you want heavier or lighter workload.
    const size_t SIZE = 10000000; // 10 million
    std::vector<int> data;
    try {
        data.resize(SIZE);
    } catch (...) {
        std::cerr << "Failed to allocate vector of size " << SIZE << '\n';
        return 1;
    }

    for (size_t i = 0; i < SIZE; ++i) {
        data[i] = static_cast<int>(i % 1000); // keep values small to avoid overflow
    }

    const int* arr = data.data();

    std::cout << "Computing sum of squares for " << SIZE << " elements.\n";

    // --- Single-threaded ---
    auto t0 = std::chrono::high_resolution_clock::now();

    long long singleResult = 0;
    for (size_t i = 0; i < SIZE; ++i) {
        long long v = arr[i];
        singleResult += v * v;
    }

    auto t1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> timeSingle = t1 - t0;

    // --- Multi-threaded (4 threads) ---
    auto t2 = std::chrono::high_resolution_clock::now();

    long long r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    size_t quarter = SIZE / 4;

    std::thread th1(sumOfSquares, arr, &r1, 0, quarter);
    std::thread th2(sumOfSquares, arr, &r2, quarter, 2 * quarter);
    std::thread th3(sumOfSquares, arr, &r3, 2 * quarter, 3 * quarter);
    std::thread th4(sumOfSquares, arr, &r4, 3 * quarter, SIZE);

    th1.join();
    th2.join();
    th3.join();
    th4.join();

    long long multiResult = r1 + r2 + r3 + r4;

    auto t3 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> timeMulti = t3 - t2;

    // --- Output ---
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "\nSingle-threaded result: " << singleResult
              << "\nTime taken (single):   " << timeSingle.count() << " seconds\n";

    std::cout << "\nMulti-threaded result:  " << multiResult
              << "\nTime taken (4 threads): " << timeMulti.count() << " seconds\n";

    if (timeMulti.count() > 0.0) {
        std::cout << "\nSpeed-up (single / multi): " << (timeSingle.count() / timeMulti.count()) << "x\n";
    }

    // Verify results match
    if (singleResult != multiResult) {
        std::cerr << "\nERROR: Results differ between single-threaded and multi-threaded runs!\n";
        return 2;
    }

    return 0;
}
