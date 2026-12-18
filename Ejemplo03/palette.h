#ifndef PALETTE_H
#define PALETTE_H

#include <vector>
#include <cstdint>

#define PALETTE_SIZE 256

extern std::vector<uint32_t> color_ramp;

void generar_paleta();

#endif 