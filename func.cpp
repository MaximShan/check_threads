#include "func.h"



std::vector<int> fil_v(int size) {
    if (size < 0) return {};
    std::vector<int> x(size);
    for (int i = 0; i < size; ++i) {
        x[i] = i + 1;
    }
    return x;
}

void sum_part(const std::vector<int>& v, int start, int end, int& result) {
    result = 0;
    for (int i = start; i < end; ++i) {
        result += v[i];
    }
}

void run_test(const std::vector<int>& count_threads,
    std::vector<std::vector<int>*>& vectors,
    const std::vector<int>& sizes)
{
    for (int num : count_threads) {
        std::cout << num << " потоков\t";

        for (int k = 0; k < 4; ++k) {
            std::vector<int>& v = *vectors[k];
            int current_size = sizes[k];

            std::vector<int> results(num);
            std::vector<std::thread> threads;

            int chunk_size = current_size / num;

            auto start_time = std::chrono::high_resolution_clock::now();

            for (int i = 0; i < num; ++i) {
                int start = i * chunk_size;
                int end = (i == num - 1) ? current_size : (i + 1) * chunk_size;

                threads.push_back(std::thread(sum_part, std::ref(v), start, end, std::ref(results[i])));
            }

            for (auto& t : threads) {
                t.join();
            }

            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration<double>(end_time - start_time);

            std::cout << duration.count() << "s\t";
        }

        std::cout << std::endl;
    }
}