#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Types.hpp"
#include "Utils.hpp"
#include "Simulator.hpp"

namespace fs = std::filesystem;

int main() { 
    std::vector<int> coreConfigs = {4, 8, 16}; // Cria os vetores de 4, 8 ou 16 cores
    std::vector<int> entryConfigs = {16, 32, 64}; // Cria os vetores de 16, 32 ou 64 entradas
    std::vector<int> lineConfigs = {64, 128}; // Cria os vetores de linhas com 64 ou 128 bytes

    fs::create_directories("relatorios"); // Cria a pasta de relatorios, para organizar melhor os arquivos

    std::ofstream csvFile("relatorios/resumo_geral.csv"); // Cria o arquivo de resumo geral para facilitar a busca dos dados
    csvFile << "Cores,Entradas,Linha_Bytes,Acessos,Hits,Misses,Miss_Rate_Pct,WriteBacks,Invalidacoes,Cache_To_Cache,Violacoes_Invariante\n";

    for (int cores : coreConfigs) { // Leitura dos arquivos de trace
        std::string inputFile = "cores/core" + std::to_string(cores) + ".txt";
        std::vector<Access> trace;
        std::string error;

        if (!loadTrace(inputFile, cores, trace, error)) {
            std::cerr << "Erro: " << error << "\n";
            continue;
        }

        for (int entries : entryConfigs) { // Combinacoes de cache e execucao
            for (int lineSize : lineConfigs) {
                std::string outName = "relatorios/relatorio_core" + std::to_string(cores) +
                                      "_ent" + std::to_string(entries) +
                                      "_line" + std::to_string(lineSize) + ".txt";

                std::ofstream outFile(outName);
                if (!outFile.is_open()) {
                    std::cerr << "Erro ao criar " << outName << "\n";
                    continue;
                }

                Stats stats = runSimulation(cores, entries, lineSize, trace, outFile);

                outFile << "\n========================================\n";
                outFile << "RESUMO DA SIMULACAO (MOESI)\n";
                outFile << "Cores: " << cores << " | Entradas: " << entries << " | Linha: " << lineSize << "B\n";
                outFile << "========================================\n";
                outFile << "Total de acessos: " << stats.accesses << "\n";
                outFile << "Total de hits: " << stats.hits << "\n";
                outFile << "Total de misses: " << stats.misses << "\n";
                outFile << "Taxa de erro (Miss Rate) geral: " << pct(stats.missRate()) << "\n";

                outFile << "Taxa de erro por core:\n";
                for (int c = 0; c < cores; c++) {
                    double coreMissRate = stats.coreAccesses[c] > 0
                        ? (100.0 * stats.coreMisses[c] / stats.coreAccesses[c])
                        : 0.0;
                    outFile << "  Core " << c << ": " << pct(coreMissRate) << " ("
                            << stats.coreMisses[c] << "/" << stats.coreAccesses[c] << ")\n";
                }

                outFile << "Total de write-backs: " << stats.writebacks << "\n";
                outFile << "Total de invalidacoes forcadas: " << stats.invalidations << "\n";
                outFile << "Total de transferencias cache-to-cache: " << stats.cacheToCache << "\n";
                outFile << "Violacoes de invariante: " << stats.invariantViolations << "\n";

                csvFile << cores << "," << entries << "," << lineSize << ","
                        << stats.accesses << "," << stats.hits << "," << stats.misses << ","
                        << std::fixed << std::setprecision(2) << stats.missRate() << ","
                        << stats.writebacks << "," << stats.invalidations << ","
                        << stats.cacheToCache << "," << stats.invariantViolations << "\n";

                std::cout << "Gerado: " << outName
                          << " | Miss Rate: " << pct(stats.missRate())
                          << " | WBs: " << stats.writebacks
                          << " | Invs: " << stats.invalidations << "\n";
            }
        }
    }

    return 0;
}
