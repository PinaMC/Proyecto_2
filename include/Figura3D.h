#ifndef FIGURA3D_H
#define FIGURA3D_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>


class Shader; 

class Figura3D {
protected:
    unsigned int VAO, VBO;
    std::vector<float> vertices;
public:
    glm::vec3 posicion;
    glm::vec3 color;
    glm::vec3 escala;

    Figura3D(glm::vec3 pos, glm::vec3 col, glm::vec3 esc);
        
    
    void inicializarPrimitiva(); 
    virtual void dibujar(Shader &shader); 
};

#endif