#include "Juego.h"

Juego::Juego() : estado(ACTIVO), puntaje(0), tiempoRestante(60.0f) {
    jugador = new Nave(glm::vec3(0.0f, 0.0f, 0.0f));
    inicializarNivel();
}

Juego::~Juego() {
    delete jugador;
}

void Juego::inicializarNivel() {
    
    enemigos.push_back(Enemigo(glm::vec3(-3.0f, 0.0f, -5.0f)));
    enemigos.push_back(Enemigo(glm::vec3(0.0f, 0.0f, -8.0f)));
    enemigos.push_back(Enemigo(glm::vec3(3.0f, 0.0f, -5.0f)));

   
    comestibles.push_back(Comestible(glm::vec3(-2.0f, 0.0f, -3.0f)));
    comestibles.push_back(Comestible(glm::vec3(2.0f, 0.0f, -3.0f)));
    comestibles.push_back(Comestible(glm::vec3(-4.0f, 0.0f, -7.0f)));
    comestibles.push_back(Comestible(glm::vec3(4.0f, 0.0f, -7.0f)));
}


bool Juego::verificarColision(Figura3D& a, Figura3D& b) {
    float distancia = glm::distance(a.posicion, b.posicion);
    return distancia < 1.0f; // Ajusta este radio según tu primitiva
}

void Juego::actualizar(float deltaTime) {
    if (estado != ACTIVO) return;

    tiempoRestante -= deltaTime;
    
    
    if (tiempoRestante <= 0.0f) {
        estado = VICTORIA;
        std::cout << "\n=== ¡VICTORIA! Sobreviviste. Puntaje Final: " << puntaje << " ===\n" << std::endl;
        return;
    }

    
    for (auto& enemigo : enemigos) {
        enemigo.actualizar(deltaTime);
        if (verificarColision(*jugador, enemigo)) {
            estado = DERROTA;
            std::cout << "\n=== DERROTA: Colisión con enemigo. ===\n" << std::endl;
            return;
        }
    }

    
    for (auto it = comestibles.begin(); it != comestibles.end(); ) {
        if (verificarColision(*jugador, *it)) {
            puntaje += 10;
            std::cout << "Comestible recolectado! Puntaje: " << puntaje << " | Tiempo: " << (int)tiempoRestante << "s" << std::endl;
            
           
            jugador->color = glm::vec3(1.0f, 1.0f, 0.0f); 
            
            it = comestibles.erase(it); 
        } else {
            ++it;
        }
    }
}