#include "raylib.h"
#include <algorithm>

int main() {
    const int b = 600;
    const int h = 600;
    const int r_circl = 80;

    int x = 0;
    int y = 0;
    float dist = 0;
    const int speed = 5;
    bool error = false;

    enum Mode{
        Keys,
        External
    };
    // Modus festlegen: Keys für Tasteneingabe, External für externe Werte (z.B. Sensoren)
    const Mode mode = External;

    //Fenster initialisieren (Breite, Höhe, Titel)
    InitWindow(b, h, "Positionvisualisierung");

    // Frame-Rate von 30 
    SetTargetFPS(30);

    // Berechne Radius Visualisierung
    const int visualizationRadius = std::min(b, h) / 2 - 10;

    // Die Hauptschleife (läuft, bis das Fenster geschlossen wird)
    while (!WindowShouldClose()) {
        error = false;
        
        if (mode == Keys){
            // Berechnung der Bewegung basierend auf den gedrückten Tasten
            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) x += speed;
            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  x -= speed;
            if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))  y += speed;
            if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))    y -= speed;

            //skaling der Werte, damit sie in die Visualisierung passen
            dist = sqrt(x * x + y * y);
            if (dist > visualizationRadius) {
                error = true;
                float scale = (visualizationRadius) / dist;
                x *= scale;
                y *= scale;
            }
        }
        else if (mode == External){
            // Hier könnte man die Werte von x und y aus einer externen Quelle (z.B. Sensor, Netzwerk) lesen
            x =200;
            y = 900;
            // Überprüfen, ob die Werte innerhalb des Visualisierungsradius liegen, andernfalls Fehler setzen
            dist = sqrt(x * x + y * y);
            if (dist > visualizationRadius) {
                error = true;
            }
        }


        // Visualisierung zeichnen
        BeginDrawing();
            // Set Background color (framebuffer clear color)
            ClearBackground(BLACK); 
            
            // Visualisierungsebene
            DrawCircle(b/2, h/2, visualizationRadius, WHITE); 
            // Visualiserung des Balls
            DrawCircleGradient(b/2+x, h/2+y, r_circl, RED, WHITE); 

            // Rand der Visualisierungsebene
            DrawRing({(float)b/2, (float)h/2}, (float)visualizationRadius, (float)visualizationRadius + 300, 0, 360, 0, BLACK);
            
            // Fehleranzeige
            if (error) {
                DrawText("Out of bounds!", 10, 10, 20, RED);
            }
        EndDrawing();
    }

    // beenden der Visualisierung
    CloseWindow();
    return 0;
}
