#include "Nave.h"


Nave::Nave(glm::vec3 pos) : Figura3D(pos, glm::vec3(0.0f, 0.5f, 1.0f), glm::vec3(1.0f)), velocidad(5.0f) {
    vertices = {
        // ================= FUSELAJE (Nave Central) =================
        // Cara izquierda (Tip, A, C)
        // Tip: (0.0f, 0.0f, -1.0f), A: (-0.2f, -0.1f, 0.5f), C: (0.0f, 0.2f, 0.5f)
         0.0f,  0.0f, -1.0f,  -0.83f,  0.55f, -0.07f,  0.5f, 1.0f,
        -0.2f, -0.1f,  0.5f,  -0.83f,  0.55f, -0.07f,  0.0f, 0.0f,
         0.0f,  0.2f,  0.5f,  -0.83f,  0.55f, -0.07f,  1.0f, 0.0f,

        // Cara derecha (Tip, C, B)
        // Tip: (0.0f, 0.0f, -1.0f), C: (0.0f, 0.2f, 0.5f), B: (0.2f, -0.1f, 0.5f)
         0.0f,  0.0f, -1.0f,   0.83f,  0.55f, -0.07f,  0.5f, 1.0f,
         0.0f,  0.2f,  0.5f,   0.83f,  0.55f, -0.07f,  0.0f, 0.0f,
         0.2f, -0.1f,  0.5f,   0.83f,  0.55f, -0.07f,  1.0f, 0.0f,

        // Cara inferior (Tip, B, A)
        // Tip: (0.0f, 0.0f, -1.0f), B: (0.2f, -0.1f, 0.5f), A: (-0.2f, -0.1f, 0.5f)
         0.0f,  0.0f, -1.0f,   0.0f,  -0.99f, -0.07f,  0.5f, 1.0f,
         0.2f, -0.1f,  0.5f,   0.0f,  -0.99f, -0.07f,  1.0f, 0.0f,
        -0.2f, -0.1f,  0.5f,   0.0f,  -0.99f, -0.07f,  0.0f, 0.0f,

        // Cara trasera (A, B, C)
        // A: (-0.2f, -0.1f, 0.5f), B: (0.2f, -0.1f, 0.5f), C: (0.0f, 0.2f, 0.5f)
        -0.2f, -0.1f,  0.5f,   0.0f,   0.0f,   1.0f,  0.0f, 0.0f,
         0.2f, -0.1f,  0.5f,   0.0f,   0.0f,   1.0f,  1.0f, 0.0f,
         0.0f,  0.2f,  0.5f,   0.0f,   0.0f,   1.0f,  0.5f, 1.0f,

        // ================= ALAS =================
        // Ala Izquierda - Arriba (Tip_Attach, L_Wing, Back_Attach)
        // Tip_Attach: (0.0f, 0.0f, -0.3f), L_Wing: (-1.0f, -0.1f, 0.6f), Back_Attach: (-0.2f, -0.1f, 0.5f)
         0.0f,  0.0f, -0.3f,   0.0f,   1.0f,   0.0f,  0.5f, 1.0f,
        -1.0f, -0.1f,  0.6f,   0.0f,   1.0f,   0.0f,  0.0f, 0.0f,
        -0.2f, -0.1f,  0.5f,   0.0f,   1.0f,   0.0f,  1.0f, 0.0f,

        // Ala Izquierda - Abajo (Tip_Attach, Back_Attach, L_Wing)
         0.0f,  0.0f, -0.3f,   0.0f,  -1.0f,   0.0f,  0.5f, 1.0f,
        -0.2f, -0.1f,  0.5f,   0.0f,  -1.0f,   0.0f,  1.0f, 0.0f,
        -1.0f, -0.1f,  0.6f,   0.0f,  -1.0f,   0.0f,  0.0f, 0.0f,

        // Ala Derecha - Arriba (Tip_Attach, Back_Attach, R_Wing)
        // Tip_Attach: (0.0f, 0.0f, -0.3f), R_Wing: (1.0f, -0.1f, 0.6f), Back_Attach: (0.2f, -0.1f, 0.5f)
         0.0f,  0.0f, -0.3f,   0.0f,   1.0f,   0.0f,  0.5f, 1.0f,
         0.2f, -0.1f,  0.5f,   0.0f,   1.0f,   0.0f,  0.0f, 0.0f,
         1.0f, -0.1f,  0.6f,   0.0f,   1.0f,   0.0f,  1.0f, 0.0f,

        // Ala Derecha - Abajo (Tip_Attach, R_Wing, Back_Attach)
         0.0f,  0.0f, -0.3f,   0.0f,  -1.0f,   0.0f,  0.5f, 1.0f,
         1.0f, -0.1f,  0.6f,   0.0f,  -1.0f,   0.0f,  1.0f, 0.0f,
         0.2f, -0.1f,  0.5f,   0.0f,  -1.0f,   0.0f,  0.0f, 0.0f,

        // ================= ALETA TRASERA =================
        // Cara Izquierda (Tail_Front, Tail_Back, Tail_Tip)
        // Tail_Front: (0.0f, 0.1f, 0.0f), Tail_Back: (0.0f, 0.1f, 0.5f), Tail_Tip: (0.0f, 0.5f, 0.5f)
         0.0f,  0.1f,  0.0f,  -1.0f,   0.0f,   0.0f,  0.0f, 0.0f,
         0.0f,  0.1f,  0.5f,  -1.0f,   0.0f,   0.0f,  1.0f, 0.0f,
         0.0f,  0.5f,  0.5f,  -1.0f,   0.0f,   0.0f,  1.0f, 1.0f,

        // Cara Derecha (Tail_Front, Tail_Tip, Tail_Back)
         0.0f,  0.1f,  0.0f,   1.0f,   0.0f,   0.0f,  0.0f, 0.0f,
         0.0f,  0.5f,  0.5f,   1.0f,   0.0f,   0.0f,  1.0f, 1.0f,
         0.0f,  0.1f,  0.5f,   1.0f,   0.0f,   0.0f,  1.0f, 0.0f
    };
    inicializarPrimitiva();
}

void Nave::mover(int direccion, float deltaTime) {
    if (direccion == 0) posicion.x -= velocidad * deltaTime; // izquierda
    if (direccion == 1) posicion.x += velocidad * deltaTime; // derecha
    if (direccion == 2) posicion.z -= velocidad * deltaTime; // adelante
    if (direccion == 3) posicion.z += velocidad * deltaTime; // atras
}