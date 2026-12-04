#pragma once
#include <vector>
#include "Types.hpp"

struct Line {
    uint32_t tag = 0;
    State state = I;
};

// Cache de um core, diretamente mapeada
class Cache {
public:
    Cache(int numEntries, int lineSize);

    uint32_t getIndex(uint32_t addr) const;
    uint32_t getTag(uint32_t addr) const;

    bool isHit(uint32_t addr) const;
    State getState(uint32_t addr) const;       // I se não estiver na cache
    void setState(uint32_t addr, State s);

    Line getLine(uint32_t index) const;        // útil p/ ver a vítima
    void install(uint32_t addr, State s);      // coloca o bloco na cache

private:
    int numEntries;
    int lineSize;
    std::vector<Line> lines;
};
