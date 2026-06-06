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

    // 1. Fenster initialisieren (Breite, Höhe, Titel)
    InitWindow(b, h, "Positionvisualisierung");

    // Frame-Rate auf 30 Bilder pro Sekunde sperren
    SetTargetFPS(30);

    // Berechne den Radius für unseren Spielbereich einmal vorab
    const int spielfeldRadius = std::min(b, h) / 2 - 10;

    // 2. Die Hauptschleife (läuft, bis das Fenster geschlossen wird)
    while (!WindowShouldClose()) {
        
        // --- HIER RECHNET DEIN SPIEL (Update) ---
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) x_diff += speed;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  x_diff -= speed;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))  y_diff += speed;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))    y_diff -= speed;

        diff = sqrt(x_diff * x_diff + y_diff * y_diff);
        if (diff > spielfeldRadius) {
            float scale = (spielfeldRadius) / diff;
            x_diff *= scale;
            y_diff *= scale;
        }

        // --- HIER ZEICHNET DEIN SPIEL (Draw) ---
        BeginDrawing();
            // Ebene 1 (Ganz unten): Der schwarze Hintergrund außerhalb des Spielfelds
            ClearBackground(BLACK); 
            
            // Ebene 2: Die weiße Spielfläche
            DrawCircle(b/2, h/2, spielfeldRadius, WHITE); 
            // Ebene 3: Dein gesteuerter Kreis (liegt jetzt ÜBER dem Weiß, aber UNTER der Maske)
            DrawCircleGradient(b/2+x_diff, h/2+y_diff, r_circl, RED, WHITE); 

            // Ebene 4 (Ganz oben): Ein dicker, schwarzer Ring, der den heraustretenden Kreis überdeckt
            // Parameter: Zentrum-X, Zentrum-Y, Innen-Radius, Außen-Radius, Start-Winkel, End-Winkel, Segmente, Farbe
            DrawRing({(float)b/2, (float)h/2}, (float)spielfeldRadius, (float)spielfeldRadius + 300, 0, 360, 0, BLACK);
            
        EndDrawing();
    }

    // 3. Ressourcen freigeben und Fenster schließen
    CloseWindow();
    return 0;
}
