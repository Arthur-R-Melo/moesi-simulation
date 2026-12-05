#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Bus.hpp"
#include "Cache.hpp"
#include "MOESI.hpp"
#include "Types.hpp"

namespace fs = std::filesystem;

static const char* stateName(State s) {
    switch (s) {
        case I: return "I";
        case S: return "S";
        case E: return "E";
        case O: return "O";
        case M: return "M";
    }
    return "?";
}

static const char* busOpName(BusOp op) {
    switch (op) {
        case NONE:     return "nenhuma";
        case BUS_RD:   return "BUS_RD";
        case BUS_RDWR: return "BUS_RDWR";
        case BUS_WR:   return "BUS_WR";
    }
    return "?";
}

static std::string pct(double v) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << v << "%";
    return os.str();
} //devolve o número arrendondado de duas casas decimais em forma de porcentagem

static std::string hex(uint32_t v) {
    std::ostringstream os;
    os << "0x" << std::hex << std::uppercase << v;
    return os.str();
} //devolve o número em forma decimal, e tudo maiúsculo

//Isso aqui é justamente as estatísticas para nossa simulação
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

static bool loadTrace(const std::string& path, int numCores, std::vector<Access>& trace, std::string& error) {
    std::ifstream in(path);
    if (!in) { //aqui ta abrindo o arquivo só, se nn abriu nn tem como fazer a análise
        error = "não foi possível abrir '" + path + "'";
        return false;
    }

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        lineNo++;
        std::istringstream ss(line);
        std::string coreTok, typeTok, addrTok;
        if (!(ss >> coreTok >> typeTok >> addrTok)) {
            if (coreTok.empty()) continue; // linha em branco
            error = path + ":" + std::to_string(lineNo) + ": linha mal formada";
            return false;
        }

        Access a;
        try {
            a.core = std::stoi(coreTok, nullptr, 16);
            a.addr = static_cast<uint32_t>(std::stoul(addrTok, nullptr, 16));
        } catch (...) {
            error = path + ":" + std::to_string(lineNo) + ": número inválido";
            return false;
        }   

        if (typeTok == "R") a.type = READ;
        else if (typeTok == "W") a.type = WRITE;
        else { //se nn for R ou W, da erro, pq se nn for read ou write o acesso faz nem sentido
            error = path + ":" + std::to_string(lineNo) + ": tipo de acesso inválido '" + typeTok + "'";
            return false;
        }

        if (a.core < 0 || a.core >= numCores) { //fora do intervalo de cores, imagina que queira acessar o core 9, sendo que estamos lendo o arquivo de 4 cores, da erro ne
            error = path + ":" + std::to_string(lineNo) + ": core " + coreTok +
                    " fora do intervalo (0.." + std::to_string(numCores - 1) + ")";
            return false;
        }

        trace.push_back(a);
    }
    return true;
}

//Isso aqui é uma verificação de consistência
//Tem uma parada que em um mesmo endereço, no máximo uma cache pode estar em M, E ou O
//dai se alguma tiver em M ou E, nenhuma outra pode ter cópia válida
static bool invariantOk(const std::vector<Cache>& caches, uint32_t addr) {
    int owners = 0, valid = 0;
    bool exclusive = false;
    for (const Cache& c : caches) {
        State s = c.getState(addr);
        if (s == I) continue;
        valid++;
        if (s == M || s == E || s == O) owners++;
        if (s == M || s == E) exclusive = true;
    }
    if (owners > 1) return false;
    if (exclusive && valid > 1) return false;
    return true;
}