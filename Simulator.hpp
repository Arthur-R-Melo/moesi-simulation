#pragma once
#include <ostream>
#include <vector>
#include "Types.hpp"

struct Stats {
    long accesses = 0;
    long hits = 0;
    long misses = 0;
    long writebacks = 0;
    long invalidations = 0;
    long cacheToCache = 0;
    long busTransactions = 0;
    long invariantViolations = 0;
    std::vector<long> coreAccesses;
    std::vector<long> coreMisses;

    double missRate() const {
        return accesses ? 100.0 * misses / accesses : 0.0;
    }
};

