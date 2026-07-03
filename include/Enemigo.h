#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "Figura3D.h"

class Enemigo : public Figura3D {
private:
    float velocidadMovi;
    bool moviendoDerecha;

public:
    Enemigo(glm::vec3 pos);
    void actualizar(float deltaTime);
};

#endif