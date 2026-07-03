//Jonathan Catalan Maldonado y Vicente Farias Piña
// comando para compilar: 
//g++ main.cpp src/*.cpp glad/src/glad.c -o entrega_final -Iinclude -Iglad/include -lglfw -lGL -ldl
// y ejecutar con ./entrega_final

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "include/Shader.h"
#include "include/Figura3D.h"
#include "include/Juego.h"

// ************************variables globales para el control de tiempo y ventana******************
GLFWwindow* window;
float deltaTime = 0.0f;
float lastFrame = 0.0f;


class Juego;
extern Juego* miJuego;

//  procesarEntrada 
void procesarEntrada(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (miJuego != nullptr) { 
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            miJuego->jugador->mover(0, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            miJuego->jugador->mover(1, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            miJuego->jugador->mover(2, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            miJuego->jugador->mover(3, deltaTime);
    }
}


Juego* miJuego;


int main() {
    
    if (!glfwInit()) return -1;
    window = glfwCreateWindow(1000, 800, "Proyecto Final - Entrega", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glEnable(GL_DEPTH_TEST);

    
    Shader nuestroShader("shaders/lighting.vert", "shaders/lighting.frag");
    
    miJuego = new Juego();

    lastFrame = static_cast<float>(glfwGetTime());
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        lastFrame = currentFrame;

        procesarEntrada(window); 
        miJuego->actualizar(deltaTime);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        nuestroShader.use();
        
        
        nuestroShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        nuestroShader.setVec3("lightPos", glm::vec3(0.0f, 5.0f, 0.0f));
        nuestroShader.setVec3("viewPos", glm::vec3(0.0f, 6.0f, 7.0f));

        
        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 6.0f, 7.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1000.0f / 800.0f, 0.1f, 100.0f);
        nuestroShader.setMat4("view", view);
        nuestroShader.setMat4("projection", projection);

        
        if (miJuego->estado == ACTIVO) {
            miJuego->jugador->dibujar(nuestroShader);

            for (auto& comestible : miJuego->comestibles) {
                comestible.dibujar(nuestroShader);
            }

            for (auto& enemigo : miJuego->enemigos) {
                enemigo.dibujar(nuestroShader);
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    delete miJuego;
    glfwTerminate();
    return 0;
}