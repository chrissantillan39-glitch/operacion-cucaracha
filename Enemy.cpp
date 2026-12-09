#include "Enemy.h"  // Incluye el molde de la clase.
    #include "Config.h" // Incluye las medidas de la pantalla. //la implementación del constructor necesita calcular la posición inicial del enemigo usando los límites de la pantalla

// Constructor que recibe el nivel actual
Enemy::Enemy(int level) {
    position.x = SCREEN_WIDTH + 30; // Aparecen justo fuera de la pantalla a la derecha.
    position.y = (float)GetRandomValue(50, SCREEN_HEIGHT - 50); // Altura aleatoria.
    active = true; // Nace activa.

    int randType = GetRandomValue(0, 100); // Saca un número del 0 al 100 para elegir tipo.
    // Si saca menos de 20 y el nivel es 2 o más, es Tanque. Su vida sube por nivel.
    if (randType < 20 && level >= 2) {
        type = 1; hp = 4 + (level - 1) * 2; radius = 25.0f; speed = 100.0f; color = BROWN;
    } 
    // Si saca menos de 50, es Rápida. Su vida sube por nivel.
    else if (randType < 50 && level >= 2) {
        type = 2; hp = 1 + (level - 1); radius = 15.0f; speed = 250.0f; color = ORANGE;
    } 
    // De lo contrario, es Normal. Su vida sube por nivel.
    else {
        type = 0; hp = 1 + (level - 1); radius = 18.0f; speed = 150.0f; color = DARKBROWN;
    }
    maxHp = hp; // Guardamos la vida máxima.
    speed += (level * 10.0f); // Aumenta velocidad base según el nivel.
}

// Actualiza la cucaracha
void Enemy::Update() {
    position.x -= speed * GetFrameTime(); // Se mueve a la izquierda (hacia el jugador).
}

// Dibuja la cucaracha
void Enemy::Draw() {
    if (!active) return; // Si no está activa, no la dibuja.
    // Dibuja el cuerpo ovalado.
    DrawEllipse((int)position.x, (int)position.y, radius, radius * 0.6f, color);
    // Dibuja los dos ojos rojos.
    DrawCircleV({position.x - radius * 0.8f, position.y - 5}, 3, RED);
    DrawCircleV({position.x - radius * 0.8f, position.y + 5}, 3, RED);
    // Dibuja las 4 patas usando líneas.
    DrawLine((int)(position.x - 10), (int)(position.y - 10), (int)(position.x - 20), (int)(position.y - 25), color);
    DrawLine((int)(position.x + 10), (int)(position.y - 10), (int)(position.x + 20), (int)(position.y - 25), color);
    DrawLine((int)(position.x - 10), (int)(position.y + 10), (int)(position.x - 20), (int)(position.y + 25), color);
    DrawLine((int)(position.x + 10), (int)(position.y + 10), (int)(position.x + 20), (int)(position.y + 25), color);

    // Si tiene más de 1 de vida, dibuja su barra de vida.
    if (maxHp > 1) {
        DrawRectangle((int)(position.x - 15), (int)(position.y - radius - 10), 30, 4, DARKGRAY); // Fondo de barra.
        // Dibuja el relleno verde de la barra proporcional a la vida que le queda.
        DrawRectangle((int)(position.x - 15), (int)(position.y - radius - 10), (int)(30.0f * hp / maxHp), 4, LIME);
    }
}