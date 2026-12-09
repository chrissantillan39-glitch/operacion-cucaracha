#pragma once // Evita la doble compilación.
#include "raylib.h" // Necesario para Vector2.

// Clase Bullet (Bala)
class Bullet {
public:
    Vector2 position; // Posición de la bala.
    float speed;      // Velocidad a la que viaja hacia la derecha.
    float radius;     // Radio (tamaño) de la bala.
    bool active;      // Bandera para saber si la bala sigue viva en juego.
    int damage;       // Cuánto daño hace al impactar.

    // Constructor: Recibe la posición, el daño (por defecto 1) y el multiplicador de tamaño.
    Bullet(Vector2 pos, int dmg = 1, float sizeMult = 1.0f);
    
    void Update(); // Declaración de la función de actualización.
    void Draw();   // Declaración de la función de dibujado.
};