#include "Enemigo.h"


Enemigo::Enemigo(glm::vec3 pos) : Figura3D(pos, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.8f)), velocidadMovi(2.0f), moviendoDerecha(true) {
    inicializarPrimitiva();
}

// se mueve de lado a lado 
void Enemigo::actualizar(float deltaTime) {
    if (moviendoDerecha) {
        posicion.x += velocidadMovi * deltaTime;
        if (posicion.x > 4.0f) moviendoDerecha = false;
    } else {
        posicion.x -= velocidadMovi * deltaTime;
        if (posicion.x < -4.0f) moviendoDerecha = true;
    }
}