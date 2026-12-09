#pragma once // Evita la doble compilación.
#include "raylib.h" // Necesario para Vector2 y Color.

// Clase Enemy (Cucaracha)
class Enemy {
public:
    Vector2 position; // Posición de la cucaracha.
    float speed;      // Velocidad de avance.
    float radius;     // Tamaño.
    int hp;           // Vida actual.
    int maxHp;        // Vida máxima (para dibujar la barra).
    int type;         // Tipo de cucaracha (0=Normal, 1=Tanque, 2=Rápida).
    bool active;      // Bandera de vida en el juego.
    Color color;      // Color de la cucaracha.

    Enemy(int level); // Constructor que recibe el nivel actual.
    void Update();    // Declaración de la función de actualización.
    void Draw();      // Declaración de la función de dibujado.
};