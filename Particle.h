#pragma once // Evita la doble compilación.
#include "raylib.h" // Necesario para usar Vector2 y Color.

// Struct: Como una clase simple para datos. Aquí guardamos las propiedades de las explosiones.
struct Particle {
    Vector2 position; // Vector2 es un tipo de dato de Raylib con "x" e "y". Guarda la posición.
    Vector2 velocity; // Guarda la dirección y velocidad (cuánto se moverá en x e y).
    float life;       // Tiempo de vida que le queda a la partícula (para que desaparezca).
    Color color;      // El color que tendrá la partícula al dibujarse.
};