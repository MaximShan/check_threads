#pragma once
#include <vector>
#include <chrono>
#include <iostream>
#include <thread>

std::vector<int> fil_v(int size);

void sum_part(const std::vector<int>& v, int start, int end, int& result);

void run_test(const std::vector<int>& count_threads,
    std::vector<std::vector<int>*>& vectors,
    const std::vector<int>& sizes);