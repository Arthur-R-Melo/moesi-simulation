#include "Utils.hpp"
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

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

string pct(double v) {
    ostringstream os;
    os << fixed << setprecision(2) << v << "%";
    return os.str();
} //devolve o número arrendondado de duas casas decimais em forma de porcentagem

string hex(uint32_t v) {
    ostringstream os;
    os << "0x" << hex << uppercase << v;
    return os.str();
} //devolve o número em hexadecimal (com 0x na frente), e tudo maiúsculo

bool loadTrace(const string& path, int numCores, vector<Access>& trace, string& error) {
    ifstream in(path);
    if (!in) { //aqui ta abrindo o arquivo só, se nn abriu nn tem como fazer a análise
        error = "não foi possível abrir '" + path + "'";
        return false;
    }

    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        istringstream ss(line);
        string coreTok, typeTok, addrTok;
        if (!(ss >> coreTok >> typeTok >> addrTok)) {
            if (coreTok.empty()) continue; // linha em branco
            error = path + ":" + to_string(lineNo) + ": linha mal formada";
            return false;
        }

        Access a;
        try {
            a.core = stoi(coreTok, nullptr, 16);
            a.addr = static_cast<uint32_t>(stoul(addrTok, nullptr, 16));
        } catch (...) {
            error = path + ":" + to_string(lineNo) + ": número inválido";
            return false;
        }   

        if (typeTok == "R") a.type = READ;
        else if (typeTok == "W") a.type = WRITE;
        else { //se nn for R ou W, da erro, pq se nn for read ou write o acesso faz nem sentido
            error = path + ":" + to_string(lineNo) + ": tipo de acesso inválido '" + typeTok + "'";
            return false;
        }

        if (a.core < 0 || a.core >= numCores) { //fora do intervalo de cores, imagina que queira acessar o core 9, sendo que estamos lendo o arquivo de 4 cores, da erro ne
            error = path + ":" + to_string(lineNo) + ": core " + coreTok +
                    " fora do intervalo (0.." + to_string(numCores - 1) + ")";
            return false;
        }

        trace.push_back(a);
    }
    return true;
}