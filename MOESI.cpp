#include "MOESI.hpp"

BusOp procBusOp(State cur, AccessType type) {
    if (type == READ) {
        if (cur == I) return BUS_RD; // read miss
        else return NONE;
    }

    if (cur == I) return BUS_RDWR; // write miss
    if (cur == S || cur == O) return BUS_WR; // write hit, mas precisa passar pro barramento p/ invalidar outras caches
    return NONE; // write hit em E ou M, não precisa passar pro barramento
}

State procNext(State cur, AccessType type, bool shared) {
    if (type == READ) {
        if (cur == I) return shared ? S : E; // read miss
        else return cur; // read hit
    }

    return M; // write hit ou miss, vai pro M
}

State snoopNext(State cur, BusOp op) {
    if (op == BUS_RD) {
        if (cur == M) return O; // continua dono da linha
        if (cur == E) return S; // downgrade
        return cur; // S, O ou I não mudam
    }

    if (op == BUS_RDWR || op == BUS_WR) {
        return I; // invalida a linha
    }

    return cur; // NONE não muda nada
}

bool snoopSupplies(State cur, BusOp op) {
    if (op == BUS_RD || op == BUS_RDWR) {
        return cur == M || cur == O || cur == E; // envia a linha
    }

    return false; // BUS_RDWR e BUS_WR não enviam a linha
}

bool needsWriteback(State s) {
    return s == M || s == O;
}