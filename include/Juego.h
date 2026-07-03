#ifndef JUEGO_H
#define JUEGO_H

#include <vector>
#include <iostream>
#include "Nave.h"
#include "Enemigo.h"
#include "Comestible.h"

enum EstadoJuego { ACTIVO, VICTORIA, DERROTA };

class Juego {
public:
    EstadoJuego estado;
    int puntaje;
    float tiempoRestante;
    Nave* jugador;
    std::vector<Enemigo> enemigos;
    std::vector<Comestible> comestibles;

    Juego();
    ~Juego();
    
    void inicializarNivel();
    void actualizar(float deltaTime);
    bool verificarColision(Figura3D& a, Figura3D& b);
};
#endif