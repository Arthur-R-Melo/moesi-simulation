#pragma once
#include <vector>
#include "Types.hpp"
#include "Cache.hpp"

struct SnoopEvent {
    int core;
    State before;
    State after;
};

struct BusResult {
    bool shared = false;           // alguma outra cache tem a linha
    bool cacheToCache = false;     // alguém enviou a linha
    int invalidations = 0;
    std::vector<SnoopEvent> events;
};

class Bus {
public:
    Bus(std::vector<Cache>& caches);

    // Envia op para todas as caches, menos a do requester
    BusResult broadcast(int requester, BusOp op, uint32_t addr);

private:
    std::vector<Cache>& caches;
};
