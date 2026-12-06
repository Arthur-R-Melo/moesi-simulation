#include <iomanip>
#include "Simulator.hpp"
#include "Bus.hpp"
#include "Cache.hpp"
#include "MOESI.hpp"
#include "Utils.hpp"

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

Stats runSimulation(int numCores, int numEntries, int lineSize, const std::vector<Access>& trace, std::ostream& out){

    std::vector<Cache> caches(numCores, Cache(numEntries, lineSize));
    Bus bus(caches);
    Stats stats; // variavel que guarda os dados para o resumo final.

    // mudamos o status de acordo com o números de cores de cada simulação
    stats.coreAccesses.resize(numCores, 0);
    stats.coreMisses.resize(numCores, 0);

    // esse for passará por todas as instruções do arquivo de entrada.
    for(size_t i = 0; i < trace.size(); i++){

        const Access& a = trace[i]; //requisicao da linha
        Cache& cacheRequesitada = caches[a.core]; 
        
        //informações da cache
        uint32_t index = cacheRequesitada.getIndex(a.addr);
        uint32_t tag = cacheRequesitada.getTag(a.addr);
        bool hit = cacheRequesitada.isHit(a.addr);
        State curState = cacheRequesitada.getState(a.addr);

        stats.accesses ++;
        stats.coreAccesses[a.core] ++;
        
        bool writeback = false;

        if(hit) stats.hits ++;
        else {

            stats.misses ++;
            stats.coreMisses[a.core]++;

            Line vitima = cacheRequesitada.getLine(index);

            if(needsWriteback(vitima.state)){

                writeback = true;
                stats.writebacks ++;
            }
        }

        BusOp operacao = procBusOp(curState, a.type);
        BusResult busRes;

        if(operacao != NONE){

            stats.busTransactions++;
            busRes = bus.broadcast(a.core, operacao, a.addr);
            stats.invalidations += busRes.invalidations;

            if(busRes.cacheToCache) stats.cacheToCache++;
        }

        State nextState = procNext(curState, a.type, busRes.shared);

        if(hit) cacheRequesitada.setState(a.addr, nextState);
        else cacheRequesitada.install(a.addr, nextState);

        if(!invariantOk(caches, a.addr)) stats.invariantViolations++;

        out << "Op " << i
              << " | Core " << a.core
              << " (" << (a.type == READ ? "R" : "W") << ")"
              << " | " << (hit ? "HIT" : "MISS")
              << " | Linha: " << index
              << " | Tag: " << hex(tag)
              << " | Proc: " << stateName(curState) << "->" << stateName(nextState);

        
        if (!busRes.events.empty()) {
            out << " | Snoop:";
            for (size_t j = 0; j < busRes.events.size(); j++) {
                out << " C" << busRes.events[j].core << ":"
                      << stateName(busRes.events[j].before) << "->"
                      << stateName(busRes.events[j].after);
            }
        }

        
        if (writeback) {
            out << " | WRITE-BACK";
        }
        if (busRes.cacheToCache) {
            out << " | CACHE-TO-CACHE";
        }

        out << '\n';
    }

    return stats;
}