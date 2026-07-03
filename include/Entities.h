#ifndef ENTITIES_H
#define ENTITIES_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

//clase base
class Figura3D {
protected:
    unsigned int VAO, VBO;
    std::vector<float> vertices;
public:
    glm::vec3 posicion;
    glm::vec3 color;
    glm::vec3 escala;

    Figura3D(glm::vec3 pos, glm::vec3 col, glm::vec3 esc) : posicion(pos), color(col), escala(esc), VAO(0), VBO(0) {}
    
    void inicializarPrimitiva() {
        // piramide base 3D
        vertices = {
            // triangulo 1
            -0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
             0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
             0.5f, 0.0f,  0.5f,  color.r, color.g, color.b,
            // tr 2
            -0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
             0.5f, 0.0f,  0.5f,  color.r, color.g, color.b,
            -0.5f, 0.0f,  0.5f,  color.r, color.g, color.b,
            // front
             0.0f,  0.8f,  0.0f,  color.r * 1.2f, color.g * 1.2f, color.b * 1.2f,
            -0.5f, 0.0f,  0.5f,  color.r, color.g, color.b,
             0.5f, 0.0f,  0.5f,  color.r, color.g, color.b,
            // der
             0.0f,  0.8f,  0.0f,  color.r * 1.1f, color.g * 1.1f, color.b * 1.1f,
             0.5f, 0.0f,  0.5f,  color.r, color.g, color.b,
             0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
            // atras
             0.0f,  0.8f,  0.0f,  color.r * 0.9f, color.g * 0.9f, color.b * 0.9f,
             0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
            -0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
            // izq
             0.0f,  0.8f,  0.0f,  color.r * 0.8f, color.g * 0.8f, color.b * 0.8f,
            -0.5f, 0.0f, -0.5f,  color.r, color.g, color.b,
            -0.5f, 0.0f,  0.5f,  color.r, color.g, color.b
        };

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        
        // pos
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // color
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }

    virtual void dibujar(Shader &shader) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, posicion);
        model = glm::scale(model, escala);
        shader.setMat4("model", model);
        
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 18);
    }
};

// clase nave
class Nave : public Figura3D {
public:
    float velocidad;
    Nave(glm::vec3 pos) : Figura3D(pos, glm::vec3(0.0f, 0.5f, 1.0f), glm::vec3(1.0f)), velocidad(5.0f) {
        inicializarPrimitiva();
    }
    void mover(int direccion, float deltaTime) {
        direccion de los controles
        if (direccion == 0) posicion.x -= velocidad * deltaTime; // A
        if (direccion == 1) posicion.x += velocidad * deltaTime; // D
        if (direccion == 2) posicion.z -= velocidad * deltaTime; // W
        if (direccion == 3) posicion.z += velocidad * deltaTime; // S
    }
};

// clase enemigo
class Enemigo : public Figura3D {
private:
    float velocidadMovi;
    bool moviendoDerecha;
public:
    Enemigo(glm::vec3 pos) : Figura3D(pos, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.8f)), velocidadMovi(2.0f), moviendoDerecha(true) {
        inicializarPrimitiva();
    }
    void actualizar(float deltaTime) {
        
        if (moviendoDerecha) {
            posicion.x += velocidadMovi * deltaTime;
            if (posicion.x > 4.0f) moviendoDerecha = false;
        } else {
            posicion.x -= velocidadMovi * deltaTime;
            if (posicion.x < -4.0f) moviendoDerecha = true;
        }
    }
};

// clase del comestible
class Comestible : public Figura3D {
public:
    Comestible(glm::vec3 pos) : Figura3D(pos, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.5f)) {
        inicializarPrimitiva();
    }
    
};

#endif