#include <iomanip>
#include "Simulator.hpp"
#include "Bus.hpp"
#include "Cache.hpp"
#include "MOESI.hpp"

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