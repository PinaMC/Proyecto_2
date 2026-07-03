#ifndef NAVE_H
#define NAVE_H

#include "Figura3D.h"

class Nave : public Figura3D {
public:
    float velocidad;
    
    
    Nave(glm::vec3 pos);
    
    
    void mover(int direccion, float deltaTime);
};

#endif