#include "fractal-serial.h"
#include <complex> // Trabajamos con números complejos
#include "palette.h" // Paleta de colores

std::complex<double> c(-0.7, 0.27015);
int max_iteraciones = 10;

uint32_t acotado(std::complex<double> z0) {
    /*
     * datos: c, Z0
     * Z_n+1 = Z_n^2 + c
     */

    int iter = 1;
    std::complex<double> z = z0;

    while (iter < max_iteraciones && std::abs(z) < 2.0) {
        z = z * z + c;
        iter++;
    }

    if (iter < max_iteraciones) {

        // Obtenemos un índice de la paleta de colores
        int index = iter % PALETTE_SIZE;

        return color_ramp[index];

    } else {

        // Si el punto no escapa, se pinta de negro
        return 0x000000FF;
    }
}

void julia_serial(double x_min, double y_min, double x_max, double y_max,
                  uint32_t width, uint32_t height, uint32_t* pixel_buffer) {

    double dx = (x_max - x_min) / width;
    double dy = (y_max - y_min) / height;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {

            double x = x_min + i * dx;
            double y = y_max - j * dy;

            // Función a dibujar
            std::complex<double> z0(x, y);

            uint32_t color = acotado(z0);

            pixel_buffer[j * width + i] = color;
        }
    }
}