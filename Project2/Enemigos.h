#pragma once
#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>

class Enemigo {
private:
    int vida;
    int nivel;
    int posX;
    int posY;
    int ancho;
    int alto;
    bool vivo;
    int direccion; // To track current movement direction

public:
    Enemigo(int posX, int posY);
    ~Enemigo();
    void mover();
    void dibujar();
    void borrar();
    void mostrarVida();
    void recibirDanio(int danio);
    void subirNivel();
    int getVida();
    int getNivel();
    int getPosX();
    int getPosY();
    int getLongitud() const {
        return ancho;
    }

    // Returns true if the enemy is alive and can cause damage
    bool chocar() const {
        return vivo && vida > 0;
    }
    void setVida(int v);
    void setNivel(int n);
    void morir();
    void perderVida(int danio);
};

Enemigo::Enemigo(int posX, int posY) {
    this->vida = 50;
    this->nivel = 1;
    this->posX = posX;
    this->posY = posY;
    this->ancho = 3;
    this->alto = 3;
    this->vivo = true;
    this->direccion = rand() % 4; // Initialize with a random direction
    srand(time(0)); // Seed for random movement
}

Enemigo::~Enemigo() {}

void Enemigo::mover() {
    if (!vivo) return;

    // Attempt to move twice per frame for faster movement
    for (int i = 0; i < 2; i++) {
        int nuevaPosX = posX;
        int nuevaPosY = posY;

        // Move in the current direction until hitting a boundary
        bool cambioDireccion = false;
        if (direccion == 0 && posY > 0) nuevaPosY--; // Up
        else if (direccion == 1 && posY < 29 - alto) nuevaPosY++; // Down
        else if (direccion == 2 && posX > 0) nuevaPosX--; // Left
        else if (direccion == 3 && posX < 119 - ancho) nuevaPosX++; // Right
        else cambioDireccion = true; // Hit boundary, change direction

        // If at boundary, choose a new random direction
        if (cambioDireccion) {
            direccion = rand() % 4; // Pick a new direction
            // Try moving in the new direction immediately
            if (direccion == 0 && posY > 0) nuevaPosY--;
            else if (direccion == 1 && posY < 29 - alto) nuevaPosY++;
            else if (direccion == 2 && posX > 0) nuevaPosX--;
            else if (direccion == 3 && posX < 119 - ancho) nuevaPosX++;
        }

        // Update positions
        posX = nuevaPosX;
        posY = nuevaPosY;
    }
}

void Enemigo::dibujar() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = posX;
    pos.Y = posY;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << " X" << std::endl;
    pos.Y++;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "/|\\" << std::endl;
    pos.Y++;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "/ \\" << std::endl;
}

void Enemigo::borrar() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = posX;
    pos.Y = posY;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "   " << std::endl;
    pos.Y++;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "   " << std::endl;
    pos.Y++;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "   " << std::endl;
}

void Enemigo::mostrarVida() {
    std::cout << "Vida Enemigo: " << vida << std::endl;
}

void Enemigo::recibirDanio(int danio) {
    perderVida(danio);
}

void Enemigo::subirNivel() {
    nivel++;
}

int Enemigo::getVida() {
    return vida;
}

int Enemigo::getNivel() {
    return nivel;
}

int Enemigo::getPosX() {
    return posX;
}

int Enemigo::getPosY() {
    return posY;
}

void Enemigo::setVida(int v) {
    vida = v;
    if (vida <= 0) morir();
}

void Enemigo::setNivel(int n) {
    nivel = n;
}

void Enemigo::morir() {
    vivo = false;
}

void Enemigo::perderVida(int danio) {
    vida -= danio;
    if (vida <= 0) morir();
}