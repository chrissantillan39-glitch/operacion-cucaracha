#include "Player.h" // Incluye el molde de la clase.
#include "Config.h" // Incluye las medidas de la pantalla.

// Constructor de la clase: Se ejecuta automáticamente al crear un Player.
Player::Player() {
    position = {70.0f, SCREEN_HEIGHT / 2.0f}; // Inicia a la izquierda, a media altura.
    speed = 6.0f;            // Velocidad base de movimiento.
    lives = 3;               // Empieza con 3 vidas.
    score = 0;               // Empieza con 0 puntos.
    level = 1;               // Empieza en nivel 1.
    fireCooldown = 0.0f;     // Listo para disparar desde el inicio.
    fireRateMult = 1.0f;     // Sin mejoras al inicio.
    bulletSizeMult = 1.0f;   // Sin mejoras al inicio.
}

// Función Update: Se llama cada frame para actualizar la lógica del jugador.
void Player::Update() {
    // IsKeyDown detecta si la tecla está presionada.
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) position.y -= speed; // Si presiona W o Flecha Arriba, sube (y disminuye).
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) position.y += speed; // Si presiona S o Flecha Abajo, baja (y aumenta).

    // Limita la posición del jugador para que no se salga de los bordes superior e inferior.
    if (position.y < 20) position.y = 20;
    if (position.y > SCREEN_HEIGHT - 20) position.y = SCREEN_HEIGHT - 20;

    // Si el cooldown es mayor a 0, le resta el tiempo que pasó desde el último frame.
    // GetFrameTime() devuelve el delta time (dt), el tiempo en segundos del último frame.
    if (fireCooldown > 0) fireCooldown -= GetFrameTime();
}

// Función Draw: Se llama cada frame para dibujar al jugador en pantalla.
void Player::Draw() {
    DrawCircleV(position, 20, DARKBLUE); // Dibuja un círculo grande (borde) en la posición.
    DrawCircleV(position, 15, BLUE);     // Dibuja un círculo más pequeño (interior).
    DrawRectangle((int)position.x + 5, (int)position.y - 5, 25, 10, GRAY); // Dibuja el cañón.
    DrawLine((int)position.x + 25, (int)position.y, SCREEN_WIDTH, (int)position.y, SKYBLUE); // Línea de mira.
}