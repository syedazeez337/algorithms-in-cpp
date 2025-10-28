#pragma once
#include <cstddef>
#include <vector>
#include <string>

namespace ch01 {

struct RunCfg {
    std::string algo;     // create, iterate (others later)
    std::string variant;  // baseline | improved | optimized
    size_t n{1000000};
    size_t reps{1};
    std::string pattern{"random"};
    bool warmup{false};
    int seed{42};
};

std::vector<int> make_input(size_t n, const std::string& pattern, int seed);

// 1) create
std::vector<int> create_baseline(size_t n);
std::vector<int> create_improved(size_t n);
std::vector<int> create_optimized(size_t n);

// 2) iterate (returns sum to prevent DCE)
long long iterate_baseline(const std::vector<int>& v);
long long iterate_improved(const std::vector<int>& v);
long long iterate_optimized(const std::vector<int>& v);

} // namespace ch01
