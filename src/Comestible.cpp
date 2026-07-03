#include "Comestible.h"


Comestible::Comestible(glm::vec3 pos) : Figura3D(pos, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.5f)) {
    inicializarPrimitiva();
}