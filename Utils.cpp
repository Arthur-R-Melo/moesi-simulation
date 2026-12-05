#include "Utils.hpp"
#include <fstream>
#include <iomanip>
#include <sstream>

const char* stateName(State s) {
    switch (s) {
        case I: return "I";
        case S: return "S";
        case E: return "E";
        case O: return "O";
        case M: return "M";
    }
    return "?";
}

const char* busOpName(BusOp op) {
    switch (op) {
        case NONE:     return "nenhuma";
        case BUS_RD:   return "BUS_RD";
        case BUS_RDWR: return "BUS_RDWR";
        case BUS_WR:   return "BUS_WR";
    }
    return "?";
}

std::string pct(double v) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << v << "%";
    return os.str();
} //devolve o número arrendondado de duas casas decimais em forma de porcentagem

std::string hex(uint32_t v) {
    std::ostringstream os;
    os << "0x" << std::hex << std::uppercase << v;
    return os.str();
} //devolve o número em forma decimal, e tudo maiúsculo

bool loadTrace(const std::string& path, int numCores, std::vector<Access>& trace, std::string& error) {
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