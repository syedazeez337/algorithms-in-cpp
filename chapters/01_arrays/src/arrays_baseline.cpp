#include "arrays.hpp"
#include <random>
#include <numeric>
#include <algorithm>

#ifdef TRACY_ENABLE
#include <tracy/Tracy.hpp>
#endif

namespace ch01 {

std::vector<int> make_input(size_t n, const std::string& pattern, int seed) {
#ifdef TRACY_ENABLE
    ZoneScopedN("make_input");
#endif
    std::vector<int> v;
    v.reserve(n);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 1'000'000);
    for (size_t i=0;i<n;i++) v.push_back(dist(rng));
    if (pattern=="sorted") std::sort(v.begin(), v.end());
    else if (pattern=="reverse") { std::sort(v.begin(), v.end()); std::reverse(v.begin(), v.end()); }
    return v;
}

// 1) CREATE
std::vector<int> create_baseline(size_t n) {
#ifdef TRACY_ENABLE
    ZoneScopedN("create_baseline");
#endif
    std::vector<int> v;               // no reserve (shows growth reallocations)
    for (size_t i=0;i<n;i++) v.push_back(int(i));
    return v;
}

std::vector<int> create_improved(size_t n) {
#ifdef TRACY_ENABLE
    ZoneScopedN("create_improved");
#endif
    std::vector<int> v;
    v.reserve(n);                     // single allocation
    for (size_t i=0;i<n;i++) v.push_back(int(i));
    return v;
}

std::vector<int> create_optimized(size_t n) {
#ifdef TRACY_ENABLE
    ZoneScopedN("create_optimized");
#endif
    std::vector<int> v(n);            // pre-size, then fill
    std::iota(v.begin(), v.end(), 0);
    return v;
}

// 2) ITERATE
long long iterate_baseline(const std::vector<int>& v) {
#ifdef TRACY_ENABLE
    ZoneScopedN("iterate_baseline");
#endif
    long long s=0;
    for (size_t i=0;i<v.size(); ++i) s += v[i];
    return s;
}

long long iterate_improved(const std::vector<int>& v) {
#ifdef TRACY_ENABLE
    ZoneScopedN("iterate_improved");
#endif
    long long s=0;
    for (int x: v) s += x;            // range-for
    return s;
}

long long iterate_optimized(const std::vector<int>& v) {
#ifdef TRACY_ENABLE
    ZoneScopedN("iterate_optimized");
#endif
    long long s=0;
    const int* p = v.data();
    const int* e = p + v.size();
    for (; p<e; ++p) s += *p;         // pointer walk
    return s;
}

} // namespace ch01
