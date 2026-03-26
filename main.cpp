#include "func.h"
#include <Windows.h>


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::vector<int> v1 = fil_v(1000);
    std::vector<int> v2 = fil_v(10000);
    std::vector<int> v3 = fil_v(100000);
    std::vector<int> v4 = fil_v(1000000);

    std::vector<std::vector<int>*> vectors = { &v1, &v2, &v3, &v4 };
    std::vector<int> sizes = { 1000, 10000, 100000, 1000000 };
    std::vector<int> count_threads = { 1, 2, 4, 8, 16 };

    std::cout << "Доступных потоков (ядер): " << std::thread::hardware_concurrency() << std::endl;
    std::cout << "\t\t1000\t\t10000\t\t100000\t\t1000000" << std::endl;

    run_test(count_threads, vectors, sizes);

    return 0;
}