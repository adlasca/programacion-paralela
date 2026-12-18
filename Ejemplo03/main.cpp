#include <iostream>
#include <cstdint>
#include <optional>

#include <fmt/core.h>
#include <fmt/format.h>

#include <SFML/Graphics.hpp> // Busca en el sistema o dependencias

#include "fractal-serial.h" // Busca dentro del proyecto
#include "palette.h"        // Paleta de colores

// Ejes en coordenadas x, y
double x_min = -1.5;
double x_max = 1.5;
double y_min = -1.0;
double y_max = 1.0;

// Tamaño de la pantalla
#define WIDTH 1600
#define HEIGHT 900

// Imagen / textura
uint32_t* buffer = nullptr;

// Variable definida en fractal-serial.cpp
extern int max_iteraciones;

int main()
{
  

    // Reservar memoria para la imagen
    buffer = new uint32_t[WIDTH * HEIGHT];

    // Crear ventana principal
    sf::RenderWindow window(
        sf::VideoMode({WIDTH, HEIGHT}),
        "Fractal Julia"
    );

    // Configurar textos en el gráfico
    sf::Font font(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    );

    // Texto principal
    sf::Text text(font, "Fractal", 24);

    text.setFillColor(sf::Color::White);
    text.setPosition({10.f, 10.f});
    text.setStyle(sf::Text::Bold);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(2.f);

    // Texto de instrucciones
    sf::Text text2(
        font,
        "MANEJAR ITERACIONES Up/Down",
        24
    );

    text2.setFillColor(sf::Color::White);
    text2.setPosition({10.f, 500.f});
    text2.setStyle(sf::Text::Bold);
    text2.setOutlineColor(sf::Color::Black);
    text2.setOutlineThickness(2.f);

    // Crear textura y sprite
    sf::Texture texture({WIDTH, HEIGHT});
    sf::Sprite sprite(texture);

    // Contar FPS
    int frames = 0;
    int fps = 0;

    sf::Clock clock;

    // Bucle principal
    while (window.isOpen())
    {
        // Procesar eventos
        while (const std::optional event = window.pollEvent())
        {
            // Cerrar ventana
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Detectar teclado
            else if (event->is<sf::Event::KeyPressed>())
            {
                const auto* keyEvent =
                    event->getIf<sf::Event::KeyPressed>();

                // Tecla ESCAPE
                if (keyEvent->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }

                // Flecha arriba: aumentar iteraciones
                else if (keyEvent->code == sf::Keyboard::Key::Up)
                {
                    max_iteraciones += 10;
                }

                // Flecha abajo: disminuir iteraciones
                else if (keyEvent->code == sf::Keyboard::Key::Down)
                {
                    max_iteraciones -= 10;

                    if (max_iteraciones < 10)
                    {
                        max_iteraciones = 10;
                    }
                }
            }
        }

        // Si se cerró la ventana, salir del bucle
        if (!window.isOpen())
        {
            break;
        }

        // Dibujar fractal Julia
        julia_serial(
            x_min,
            y_min,
            x_max,
            y_max,
            WIDTH,
            HEIGHT,
            buffer
        );

        // Actualizar textura
        texture.update(
            reinterpret_cast<const uint8_t*>(buffer)
        );

        // Medir FPS
        frames++;

        if (clock.getElapsedTime().asSeconds() >= 1.0f)
        {
            fps = frames;
            frames = 0;
            clock.restart();

            // Mostrar FPS en la terminal
            std::cout << "FPS: " << fps << std::endl;
        }

        // Mostrar información del fractal
        auto msg = fmt::format(
            "Fractal - Iteraciones: {}, FPS: {}",
            max_iteraciones,
            fps
        );

        text.setString(msg);

        // Limpiar pantalla
        window.clear();

        // Dibujar fractal
        window.draw(sprite);

        // Dibujar información
        window.draw(text);
        window.draw(text2);

        // Mostrar ventana
        window.display();
    }

    // Liberar memoria
    delete[] buffer;

    return 0;
}