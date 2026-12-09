#include "raylib.h"  // Incluye la librería gráfica.
#include <vector>    // Para los vectores dinámicos.
#include <algorithm> // Para std::remove_if (limpieza de memoria).
#include <fstream>   // Para leer y escribir el archivo de highscores.

// Incluimos todos nuestros archivos modulares.
#include "Config.h"
#include "Particle.h"
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"

// Enum: Lista de nombres para representar los estados del juego.
enum GameState { PLAYING, UPGRADING, GAMEOVER, PAUSED };

// Función que crea las partículas cuando muere un enemigo.
void SpawnParticles(std::vector<Particle>& particles, Vector2 pos, Color color) {
    for (int i = 0; i < 10; i++) { // Crea 10 partículas por muerte.
        Particle p; // Crea una partícula temporal.
        p.position = pos; // La coloca en la posición del enemigo muerto.
        // Le da velocidad aleatoria en X e Y para que salgan disparadas a los lados.
        p.velocity = { (float)GetRandomValue(-150, 150), (float)GetRandomValue(-150, 150) };
        p.life = 0.5f; // Vivirá medio segundo.
        p.color = color; // Toma el color del enemigo muerto.
        particles.push_back(p); // La guarda en el vector global de partículas.
    }
}

// Función que dibuja el fondo de guerra procedural.
void DrawWarBackground() {
    // Gradiente de colores oscuros.
    Color topColor = { 18, 24, 34, 255 };
    Color bottomColor = { 28, 36, 48, 255 };
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, topColor, bottomColor);

    // Cuadrícula táctica.
    Color gridColor = { 45, 60, 78, 90 };
    for (int x = 0; x < SCREEN_WIDTH; x += 50) DrawLine(x, 0, x, SCREEN_HEIGHT, gridColor);
    for (int y = 0; y < SCREEN_HEIGHT; y += 50) DrawLine(0, y, SCREEN_WIDTH, y, gridColor);

    // Panel lateral izquierdo.
    DrawRectangle(0, 0, 110, SCREEN_HEIGHT, Fade(BLACK, 0.25f));
    DrawLineEx({ 110.0f, 0.0f }, { 110.0f, (float)SCREEN_HEIGHT }, 3.0f, Fade(SKYBLUE, 0.35f));

    // Bordes superior e inferior.
    DrawRectangle(0, 0, SCREEN_WIDTH, 6, Fade(GOLD, 0.35f));
    DrawRectangle(0, SCREEN_HEIGHT - 6, SCREEN_WIDTH, 6, Fade(GOLD, 0.35f));
}

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Operacion Cucaracha - Modularizado"); // Abre la ventana.
    InitAudioDevice(); // Inicia el sistema de audio.
    SetTargetFPS(60);  // Limita a 60 FPS.
    srand(time(NULL)); // Semilla aleatoria basada en la hora.

    // Carga los sonidos.
    Sound shootSound = LoadSound("assets/shoot.wav");
    Sound hitSound = LoadSound("assets/hit.wav");
    Sound hurtSound = LoadSound("assets/hurt.wav");

    // Lee el Highscore al iniciar.
    int highScore = 0;
    std::ifstream fileIn("highscores.txt");
    if (fileIn.is_open()) {
        fileIn >> highScore;
        fileIn.close();
    }

    GameState state = PLAYING; // El estado inicial es jugando.
    Player player; // Instancia del jugador.
    std::vector<Bullet> bullets; // Vector de balas.
    std::vector<Enemy> enemies; // Vector de enemigos.
    std::vector<Particle> particles; // Vector de partículas.

    float spawnTimer = 0.0f; // Temporizador para la aparición de enemigos.
    float spawnInterval = 1.5f; // Aparece uno cada 1.5 segundos.
    int upgradeChoice = -1; // Para saber qué tarjeta se eligió.
    bool scoreSaved = false; // Bandera para guardar el récord solo una vez.
    int nextLevelScore = 600; // Puntaje para subir de nivel (se duplica).

    // Bucle principal del juego.
    while (!WindowShouldClose()) {
        float dt = GetFrameTime(); // Delta time (tiempo del último frame).

        // Lógica de Pausa.
        if (IsKeyPressed(KEY_P) && state != GAMEOVER && state != UPGRADING) {
            if (state == PLAYING) state = PAUSED;
            else if (state == PAUSED) state = PLAYING;
        }

        // Si estamos jugando...
        if (state == PLAYING) {
            player.Update(); // Actualiza al jugador.

            // Disparar.
            if ((IsKeyDown(KEY_SPACE) || IsMouseButtonDown(MOUSE_BUTTON_LEFT)) && player.fireCooldown <= 0) {
                bullets.push_back(Bullet({player.position.x + 25, player.position.y}, 1, player.bulletSizeMult));
                player.fireCooldown = 0.2f / player.fireRateMult;
                PlaySound(shootSound);
            }

            // Subir de nivel.
            if (player.score >= nextLevelScore) {
                state = UPGRADING;
                player.level++;
                nextLevelScore *= 2; // Dificultad exponencial (600 -> 1200 -> 2400).
                spawnInterval = std::max(0.5f, spawnInterval - 0.20f); // Enemigos aparecen más rápido.
            }

            // Generar enemigos.
            spawnTimer += dt;
            if (spawnTimer >= spawnInterval) {
                enemies.push_back(Enemy(player.level));
                spawnTimer = 0;
            }

            // Actualizar balas.
            for (auto& b : bullets) b.Update();

            // Actualizar partículas.
            for (auto& p : particles) {
                p.position.x += p.velocity.x * dt;
                p.position.y += p.velocity.y * dt;
                p.life -= dt;
            }

            // Actualizar enemigos y detectar colisiones.
            for (auto& e : enemies) {
                e.Update();

                // Colisión enemigo-jugador o si el enemigo cruza el borde izquierdo.
                if (e.active && (CheckCollisionCircles(e.position, e.radius, player.position, 20.0f) || e.position.x < 0)) {
                    e.active = false;
                    player.lives--;
                    PlaySound(hurtSound);
                    if (player.lives <= 0) state = GAMEOVER;
                }

                // Colisión bala-enemigo.
                for (auto& b : bullets) {
                    if (e.active && b.active && CheckCollisionCircles(e.position, e.radius, b.position, b.radius)) {
                        b.active = false;
                        e.hp -= b.damage;
                        if (e.hp <= 0) { // Si el enemigo muere...
                            e.active = false;
                            player.score += (e.type == 1) ? 30 : 10; // Da más puntos si es tanque.
                            PlaySound(hitSound);
                            SpawnParticles(particles, e.position, e.color); // Genera partículas.
                        }
                    }
                }
            }

            // Limpieza de memoria eficiente (elimina inactivos).
            bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return !b.active; }), bullets.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& e) { return !e.active; }), enemies.end());
            particles.erase(std::remove_if(particles.begin(), particles.end(), [](const Particle& p) { return p.life <= 0.0f; }), particles.end());
        }
        // Si estamos en el menú de mejoras...
        else if (state == UPGRADING) {
            if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) upgradeChoice = 0;
            else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) upgradeChoice = 1;
            else if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) upgradeChoice = 2;

            if (upgradeChoice != -1) {
                if (upgradeChoice == 0) player.fireRateMult *= 1.2f;     // +20% cadencia.
                else if (upgradeChoice == 1) player.bulletSizeMult *= 1.3f; // +30% calibre.
                else if (upgradeChoice == 2) player.lives++;                 // +1 vida.
                upgradeChoice = -1;
                state = PLAYING;
            }
        }
        // Si es Game Over...
        else if (state == GAMEOVER) {
            // Guardar Highscore.
            if (!scoreSaved && player.score > highScore) {
                highScore = player.score;
                std::ofstream fileOut("highscores.txt");
                if (fileOut.is_open()) {
                    fileOut << highScore;
                    fileOut.close();
                }
                scoreSaved = true;
            }

            // Reiniciar juego con 'R'.
            if (IsKeyPressed(KEY_R)) {
                player = Player();
                bullets.clear(); enemies.clear(); particles.clear();
                spawnTimer = 0; spawnInterval = 1.5f;
                nextLevelScore = 600;
                scoreSaved = false;
                state = PLAYING;
            }
        }

        // --- DIBUJADO ---
        BeginDrawing();
        DrawWarBackground(); // Fondo.

        // Partículas con transparencia.
        for (auto& p : particles) DrawCircleV(p.position, 4, Fade(p.color, p.life * 2.0f));
        
        player.Draw();
        for (auto& b : bullets) b.Draw();
        for (auto& e : enemies) e.Draw();

        // UI.
        DrawText(TextFormat("PUNTOS: %d", player.score), 20, 20, 30, GOLD);
        DrawText(TextFormat("NIVEL: %d", player.level), 20, 60, 30, SKYBLUE);
        DrawText(TextFormat("VIDAS: %d", player.lives), 20, 100, 30, RED);
        DrawText(TextFormat("RECORD: %d", highScore), SCREEN_WIDTH - 200, 20, 30, YELLOW);
        DrawText(TextFormat("SIGUIENTE NIVEL: %d", nextLevelScore), 20, 140, 20, LIGHTGRAY);

        // Pantalla de mejoras.
        if (state == UPGRADING) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.8f));
            DrawText("¡NIVEL ALCANZADO!", SCREEN_WIDTH/2 - MeasureText("¡NIVEL ALCANZADO!", 40)/2, 100, 40, GOLD);

            // Tarjetas de mejoras.
            DrawRectangle(100, 200, 220, 200, Fade(DARKGREEN, 0.9f));
            DrawRectangleLines(100, 200, 220, 200, LIME);
            DrawText("[1] CADENCIA", 130, 240, 20, WHITE);
            DrawText("+20% Velocidad", 130, 280, 15, LIGHTGRAY);
            DrawText("de Disparo", 130, 300, 15, LIGHTGRAY);

            DrawRectangle(365, 200, 220, 200, Fade(DARKBLUE, 0.9f));
            DrawRectangleLines(365, 200, 220, 200, BLUE);
            DrawText("[2] CALIBRE", 395, 240, 20, WHITE);
            DrawText("+30% Tamaño", 395, 280, 15, LIGHTGRAY);
            DrawText("de Balas", 395, 300, 15, LIGHTGRAY);

            DrawRectangle(630, 200, 220, 200, Fade(MAROON, 0.9f));
            DrawRectangleLines(630, 200, 220, 200, RED);
            DrawText("[3] VIDA", 660, 240, 20, WHITE);
            DrawText("+1 Vida extra", 660, 280, 15, LIGHTGRAY);
        }

        // Pantalla Game Over.
        if (state == GAMEOVER) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.85f));
            DrawText("SOLDADO CAIDO", SCREEN_WIDTH/2 - MeasureText("SOLDADO CAIDO", 50)/2, SCREEN_HEIGHT/2 - 120, 50, RED);

            // Dibujo manual del soldado caído (sin línea de mira).
            DrawCircleV({(float)SCREEN_WIDTH/2, (float)SCREEN_HEIGHT/2 - 50}, 20, DARKBLUE);
            DrawCircleV({(float)SCREEN_WIDTH/2, (float)SCREEN_HEIGHT/2 - 50}, 15, BLUE);
            DrawRectangle(SCREEN_WIDTH/2 + 5, SCREEN_HEIGHT/2 - 55, 10, 25, GRAY); // Cañón abajo.
            DrawCircleV({(float)SCREEN_WIDTH/2 - 15, (float)SCREEN_HEIGHT/2 - 60}, 3, RED); // Chispas.
            DrawCircleV({(float)SCREEN_WIDTH/2 + 20, (float)SCREEN_HEIGHT/2 - 40}, 4, ORANGE);

            // Textos finales.
            DrawText(TextFormat("PUNTOS: %d", player.score), SCREEN_WIDTH/2 - MeasureText(TextFormat("PUNTOS: %d", player.score), 30)/2, SCREEN_HEIGHT/2 + 20, 30, WHITE);
            DrawText(TextFormat("RECORD MÁXIMO: %d", highScore), SCREEN_WIDTH/2 - MeasureText(TextFormat("RECORD MÁXIMO: %d", highScore), 30)/2, SCREEN_HEIGHT/2 + 60, 30, YELLOW);
            DrawText("Presiona 'R' para reiniciar", SCREEN_WIDTH/2 - MeasureText("Presiona 'R' para reiniciar", 20)/2, SCREEN_HEIGHT/2 + 110, 20, GRAY);
        }

        // Pantalla de Pausa.
        if (state == PAUSED) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.6f));
            DrawText("JUEGO EN PAUSA", SCREEN_WIDTH/2 - MeasureText("JUEGO EN PAUSA", 50)/2, SCREEN_HEIGHT/2 - 25, 50, WHITE);
            DrawText("Presiona 'P' para continuar", SCREEN_WIDTH/2 - MeasureText("Presiona 'P' para continuar", 20)/2, SCREEN_HEIGHT/2 + 30, 20, LIGHTGRAY);
        }

        EndDrawing(); // Muestra el frame en pantalla.
    }

    // Limpieza final antes de salir.
    UnloadSound(shootSound);
    UnloadSound(hitSound);
    UnloadSound(hurtSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}