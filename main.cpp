#include "raylib.h"
#include <algorithm>

int main() {
    const int b = 600;
    const int h = 600;
    const int r_circl = 80;

    int x_diff = 0;
    int y_diff = 0;
    float diff = 0;

    const int speed = 5;

    //Fenster initialisieren (Breite, Höhe, Titel)
    InitWindow(b, h, "Positionvisualisierung");

    // Frame-Rate von 30 
    SetTargetFPS(30);

    // Berechne Radius Visualisierung
    const int visualizationRadius = std::min(b, h) / 2 - 10;

    // Die Hauptschleife (läuft, bis das Fenster geschlossen wird)
    while (!WindowShouldClose()) {
        
        // Berechnung der Bewegung basierend auf den gedrückten Tasten
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) x_diff += speed;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  x_diff -= speed;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))  y_diff += speed;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))    y_diff -= speed;

        diff = sqrt(x_diff * x_diff + y_diff * y_diff);
        if (diff > visualizationRadius) {
            float scale = (visualizationRadius) / diff;
            x_diff *= scale;
            y_diff *= scale;
        }

        // Visualisierung zeichnen
        BeginDrawing();
            // Set Background color (framebuffer clear color)
            ClearBackground(BLACK); 
            
            // Visualisierungsebene
            DrawCircle(b/2, h/2, visualizationRadius, WHITE); 
            // Visualiserung des Balls
            DrawCircleGradient(b/2+x_diff, h/2+y_diff, r_circl, RED, WHITE); 

            // Rand der Visualisierungsebene
            DrawRing({(float)b/2, (float)h/2}, (float)visualizationRadius, (float)visualizationRadius + 300, 0, 360, 0, BLACK);
            
        EndDrawing();
    }

    // beenden der Visualisierung
    CloseWindow();
    return 0;
}
