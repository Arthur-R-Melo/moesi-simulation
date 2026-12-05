#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "Types.hpp"

const char* stateName(State s);
const char* busOpName(BusOp op);
std::string pct(double v);
std::string hex(uint32_t v);
bool loadTrace(const std::string& path, int numCores,
               std::vector<Access>& trace, std::string& error);