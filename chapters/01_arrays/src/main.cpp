#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <vector>
#include <iostream>
#include "arrays.hpp"

#ifdef TRACY_ENABLE
#include <tracy/Tracy.hpp>
#endif

using Clock = std::chrono::high_resolution_clock;

static void print_usage() {
    std::cout << "Usage: arrays.exe --algo=<create|iterate> --variant=<baseline|improved|optimized>"
                 " --n=<size> --reps=<R> --pattern=<random|sorted|reverse>"
                 " [--warmup] [--idle-start-ms=<ms>] [--idle-ms=<ms>]\n";
}

struct ExtraCfg { int idle_start_ms = 0; int idle_ms = 0; };

static ch01::RunCfg parse(int argc, char** argv, ExtraCfg& extra) {
    ch01::RunCfg cfg;
    for (int i=1;i<argc;i++) {
        std::string a = argv[i];
        if (a.rfind("--algo=",0)==0) cfg.algo = a.substr(7);
        else if (a.rfind("--variant=",0)==0) cfg.variant = a.substr(10);
        else if (a.rfind("--n=",0)==0) cfg.n = std::stoull(a.substr(4));
        else if (a.rfind("--reps=",0)==0) cfg.reps = std::stoull(a.substr(7));
        else if (a.rfind("--pattern=",0)==0) cfg.pattern = a.substr(10);
        else if (a == "--warmup") cfg.warmup = true;
        else if (a.rfind("--seed=",0)==0) cfg.seed = std::stoi(a.substr(7));
        else if (a.rfind("--idle-ms=",0)==0) extra.idle_ms = std::stoi(a.substr(10));
        else if (a.rfind("--idle-start-ms=",0)==0) extra.idle_start_ms = std::stoi(a.substr(16));
        else { print_usage(); std::exit(1); }
    }
    if (cfg.algo.empty() || cfg.variant.empty()) { print_usage(); std::exit(1); }
    return cfg;
}

int main(int argc, char** argv) {
#ifdef TRACY_ENABLE
    ZoneScopedN("arrays::main");
    TracyMessageL("arrays.exe startup");
#endif
    ExtraCfg extra;
    auto cfg = parse(argc, argv, extra);

#ifdef TRACY_ENABLE
    if (extra.idle_start_ms > 0) {
        ZoneScopedN("idle_start_wait_for_profiler");
        std::this_thread::sleep_for(std::chrono::milliseconds(extra.idle_start_ms));
    }
#endif

    auto input = ch01::make_input(cfg.n, cfg.pattern, cfg.seed);

    if (cfg.warmup) {
        for (size_t i=0;i<cfg.reps;i++) {
#ifdef TRACY_ENABLE
            ZoneScopedN("warmup");
#endif
            (void)input.size();
        }
    }

    std::vector<long long> times;
    for (size_t i=0;i<cfg.reps;i++) {
#ifdef TRACY_ENABLE
        ZoneScopedN("timed_run");
#endif
        auto t0 = Clock::now();

        if (cfg.algo=="create") {
#ifdef TRACY_ENABLE
            ZoneScopedN("algo::create");
#endif
            if (cfg.variant=="baseline") (void)ch01::create_baseline(cfg.n);
            else if (cfg.variant=="improved") (void)ch01::create_improved(cfg.n);
            else (void)ch01::create_optimized(cfg.n);
        } else if (cfg.algo=="iterate") {
#ifdef TRACY_ENABLE
            ZoneScopedN("algo::iterate");
#endif
            volatile long long sink = 0;
            if (cfg.variant=="baseline") sink = ch01::iterate_baseline(input);
            else if (cfg.variant=="improved") sink = ch01::iterate_improved(input);
            else sink = ch01::iterate_optimized(input);
            (void)sink;
        } else {
            std::fprintf(stderr, "Algo not yet implemented: %s\n", cfg.algo.c_str());
            return 2;
        }

        auto t1 = Clock::now();
        auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count();
        times.push_back(ns);
#ifdef TRACY_ENABLE
        FrameMark;
#endif
    }

    long long sum = 0; for (auto v: times) sum += v;
    double avg_ns = double(sum)/double(times.size());
    std::printf("algo=%s, variant=%s, n=%zu, reps=%zu, avg_ns=%.0f\n",
        cfg.algo.c_str(), cfg.variant.c_str(), cfg.n, cfg.reps, avg_ns);

#ifdef TRACY_ENABLE
    if (extra.idle_ms > 0) {
        ZoneScopedN("idle_end_wait_for_profiler");
        std::this_thread::sleep_for(std::chrono::milliseconds(extra.idle_ms));
    }
#endif
    return 0;
}
