#pragma once
#include <iostream>
#include <windows.h>

class Jugador {
private:
    int vida;
    int nivel;
    int posX;
    int posY;
    bool vivo;

public:
    int ancho;
    int alto;
    Jugador(int posX, int posY);
    ~Jugador();
    void mover(int tecla);
    void dibujar();
    void borrar();
    void mostrarVida();
    void defenderse();
    void subirNivel();
    int getVida();
    int getNivel();
    int getPosX(); // Added getter
    int getPosY(); // Added getter
    void setPosX(int x) {
        posX = x;
    }

    void setPosY(int y) {
        posY = y;
    }
    int getAncho() const { return ancho; }
    int getAlto() const { return alto; }
    void setVida(int v);
    void setNivel(int n);
    void morir();
    void perderVida(int danio);
};

Jugador::Jugador(int posX, int posY) {
    this->vida = 100;
    this->nivel = 1;
    this->posX = posX;
    this->posY = posY;
    this->ancho = 3; // Ancho del jugador
    this->alto = 3;  // Alto del jugador
    this->vivo = true;
}

Jugador::~Jugador() {}

void Jugador::mover(int tecla) {
    if (!vivo) return;

    int nuevaPosX = posX;
    int nuevaPosY = posY;

    // Calcula la nueva posición basada en la tecla presionada
    if (tecla == 72 && posY > 0) nuevaPosY--; // Arriba
    else if (tecla == 80 && posY < 29 - alto) nuevaPosY++; // Abajo
    else if (tecla == 75 && posX > 0) nuevaPosX--; // Izquierda
    else if (tecla == 77 && posX < 119 - ancho) nuevaPosX++; // Derecha

    // Actualiza las posiciones
    posX = nuevaPosX;
    posY = nuevaPosY;
}

void Jugador::dibujar() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = posX;
    pos.Y = posY;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << " O" << std::endl;
    pos.Y++;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "/|\\" << std::endl;
    pos.Y++;
    SetConsoleCursorPosition(hConsole, pos);
    std::cout << "/ \\" << std::endl;
}

void Jugador::borrar() {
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

void Jugador::mostrarVida() {
    std::cout << "Vida: " << vida << std::endl;
}

void Jugador::defenderse() {
    // Placeholder
}

void Jugador::subirNivel() {
    nivel++;
}

int Jugador::getVida() {
    return vida;
}

int Jugador::getNivel() {
    return nivel;
}

int Jugador::getPosX() {
    return posX;
}

int Jugador::getPosY() {
    return posY;
}

void Jugador::setVida(int v) {
    vida = v;
    if (vida <= 0) morir();
}

void Jugador::setNivel(int n) {
    nivel = n;
}

void Jugador::morir() {
    vivo = false;
}

void Jugador::perderVida(int danio) {
    vida -= danio;
    if (vida <= 0) morir();
}