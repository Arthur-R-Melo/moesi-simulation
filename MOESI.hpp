#pragma once
#include "Types.hpp"

// Tabela de transições do MOESI (cur = I significa miss)

// Lado do processador
BusOp procBusOp(State cur, AccessType type);                    // o que vai pro barramento
State procNext(State cur, AccessType type, bool shared);        // próximo estado

// Lado do barramento (outra cache fez op)
State snoopNext(State cur, BusOp op);
bool snoopSupplies(State cur, BusOp op);                        // envia a linha?

// Substituição de linha
bool needsWriteback(State s);                                   // true p/ M e O
