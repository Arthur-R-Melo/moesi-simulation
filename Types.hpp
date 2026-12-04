#pragma once
#include <cstdint>

enum State { I, S, E, O, M };
enum AccessType { READ, WRITE };
enum BusOp { NONE, BUS_RD, BUS_RDX, BUS_UPGR };

struct Access {
    int core;
    AccessType type;
    uint32_t addr;
};
