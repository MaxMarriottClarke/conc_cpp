#include <iostream>
#include <vector>
#include <chrono>
#include "accumulate.h"

int main()
{
    const size_t N = 10'000'000; // big enough to measure

    std::vector<int> data(N, 1);

    //  SINGLE THREAD 
    auto start1 = std::chrono::high_resolution_clock::now();

    int sum1 = single_accumulate(data.begin(), data.end(), 0);

    auto end1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time1 = end1 - start1;

    //  PARALLEL 
    unsigned long used_threads = 0;

    auto start2 = std::chrono::high_resolution_clock::now();

    int sum2 = parallel_accumulate(data.begin(), data.end(), 0, used_threads);

    auto end2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time2 = end2 - start2;

    //  MEMORY ESTIMATE 
    size_t data_memory = data.size() * sizeof(int);
    size_t thread_overhead = used_threads * sizeof(std::thread);
    size_t result_memory = used_threads * sizeof(int);

    //  OUTPUT 
    std::cout << "Single-threaded:\n";
    std::cout << "  Sum = " << sum1 << "\n";
    std::cout << "  Time = " << time1.count() << " sec\n";
    std::cout << "  Threads = 1\n\n";

    std::cout << "Parallel:\n";
    std::cout << "  Sum = " << sum2 << "\n";
    std::cout << "  Time = " << time2.count() << " sec\n";
    std::cout << "  Threads = " << used_threads << "\n\n";

    std::cout << "Memory (approx):\n";
    std::cout << "  Data = " << data_memory / (1024 * 1024) << " MB\n";
    std::cout << "  Thread overhead = " << thread_overhead << " bytes\n";
    std::cout << "  Result storage = " << result_memory << " bytes\n";

    return 0;
}
