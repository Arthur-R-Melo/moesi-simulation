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

    /**
    * @brief Executa a simulação do protocolo de coerência MOESI para um trace de memória.
    * 
    * @param numCores Quantidade de núcleos do sistema (4, 8 ou 16).
    * @param numEntries Número de linhas (entradas) em cada cache (16, 32 ou 64).
    * @param lineSize Tamanho de cada linha da cache em bytes (64 ou 128).
    * @param trace Vetor ordenado com todas as requisições de memória lidas do arquivo.
    * @param saida Fluxo de saída que o log de cada operação será gravado.
    * @return Stats Estrutura com os contadores consolidados (taxa de erro, write-backs, invalidações, etc.).
    */
    Stats runSimulation(int numCores, int numEntries, int lineSize,const std::vector<Access>& trace, std::ostream& saida);

