#include "Bullet.h" // Incluye el molde de la clase.
#include "Config.h" // Incluye el ancho de la pantalla.

// Constructor: Se ejecuta al crear una bala nueva.
Bullet::Bullet(Vector2 pos, int dmg, float sizeMult) {
    position = pos;                // Recibe la posición desde donde se disparó.
    speed = 700.0f;                // Velocidad constante.
    radius = 5.0f * sizeMult;      // Aplica el multiplicador si el jugador mejoró el calibre.
    active = true;                 // Nace activa.
    damage = dmg;                  // Asigna el daño.
}

// Actualiza la bala
void Bullet::Update() {
    position.x += speed * GetFrameTime(); // Mueve la bala hacia la derecha con delta time.
    if (position.x > SCREEN_WIDTH) active = false; // Si sale de pantalla, se marca como inactiva para borrarla.
}

// Dibuja la bala
void Bullet::Draw() {
    if (active) DrawCircleV(position, radius, YELLOW); // Solo se dibuja si está activa.
}