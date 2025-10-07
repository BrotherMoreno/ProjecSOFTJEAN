#pragma once

class Proyectil {
public:
    int x, y;
    int dx, dy; // Direction
    bool activo;

    Proyectil(int startX, int startY, int dirX, int dirY)
        : x(startX), y(startY), dx(dirX), dy(dirY), activo(true) {}

    void mover() {
        x += 2 * dx;
        y += 2 * dy;
        if (x < 0 || x >= 120 || y < 0 || y >= 29) {
            activo = false;
        }
    }

    void dibujar() {
        if (activo && x >= 0 && x < 120 && y >= 0 && y < 29) {
            Console::SetCursorPosition(x, y);
            std::cout << "o";
        }
    }

    void borrar() {
        if (activo && x >= 0 && x < 120 && y >= 0 && y < 29) {
            Console::SetCursorPosition(x, y);
            std::cout << " ";
        }
    }
};