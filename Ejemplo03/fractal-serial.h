
//controlamos doble insercion por el preprocesador
#ifndef FRACTAR_SERIAL_H
#define FRACTAR_SERIAL_H

#include <cstdint>

void julia_serial(double x_min, double y_min, double x_max, double y_max,
uint32_t with, uint32_t height, uint32_t* pixel_buffer
);

#endif //FRACTAL_SERIAL_H

