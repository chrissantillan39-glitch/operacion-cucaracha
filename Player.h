#pragma once // Evita la doble compilación.
#include "raylib.h" // Necesario para Vector2.

// Class: Molde para crear objetos. Aquí creamos la clase del Jugador.
class Player {
public: // "public" significa que estas variables se pueden leer desde fuera de la clase.
    Vector2 position;     // Coordenada (x, y) del jugador en la pantalla.
    float speed;          // Qué tan rápido se mueve arriba y abajo.
    int lives;            // Vidas restantes.
    int score;            // Puntos acumulados.
    int level;            // Nivel actual de dificultad.
    float fireCooldown;   // Tiempo de espera entre disparos (para no disparar infinito en un frame).
    float fireRateMult;   // Multiplicador de velocidad de disparo (mejora).
    float bulletSizeMult; // Multiplicador de tamaño de bala (mejora).

    Player();       // Declaración del constructor (se implementa en el .cpp).
    void Update();  // Declaración de la función de actualización.
    void Draw();    // Declaración de la función de dibujado.
};