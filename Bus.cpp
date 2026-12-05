#include "Bus.hpp"
#include "MOESI.hpp"

Bus::Bus(std::vector<Cache>& caches) : caches(caches) {}

BusResult Bus::broadcast(int requester, BusOp op, uint32_t addr) {
    BusResult result;
    for (int i = 0; i < caches.size(); i++) {
        if (i == requester) continue;

        State before = caches[i].getState(addr);
        if (before == I) continue; // não tem a linha na cache, ent n precisa fazer nada

        result.shared = true;
        
        State after = snoopNext(before, op);

        if (snoopSupplies(before, op)) {
            result.cacheToCache = true;
        }
        if (after == I) {
            result.invalidations++;
        }

        caches[i].setState(addr, after);

        SnoopEvent event;
        event.core = i;
        event.before = before;
        event.after = after;
        result.events.push_back(event);
    }
    return result;
}
