#include "Cache.hpp"

Cache::Cache(int numEmtries, int lineSize) {
    this->numEntries = numEmtries;
    this->lineSize = lineSize;
    lines.resize(numEntries);
}

uint32_t Cache::getIndex(uint32_t addr) const {
    return (addr / lineSize) % numEntries;
}

uint32_t Cache::getTag(uint32_t addr) const {
    return addr / lineSize / numEntries;
}

bool Cache::isHit(uint32_t addr) const {
    Line line = lines[getIndex(addr)];
    return line.tag == getTag(addr) && line.state != I;
}

State Cache::getState(uint32_t addr) const {
    Line line = lines[getIndex(addr)];
    if (line.tag == getTag(addr)) {
        return line.state;
    } else {
        return I;
    }
}

void Cache::setState(uint32_t addr, State s) {
    Line& line = lines[getIndex(addr)];
    if (line.tag == getTag(addr)) {
        line.state = s;
    }
}

Line Cache::getLine(uint32_t index) const {
    return lines[index];
} 

void Cache::install(uint32_t addr, State s) {
    Line& line = lines[getIndex(addr)];
    line.tag = getTag(addr);
    line.state = s;
}