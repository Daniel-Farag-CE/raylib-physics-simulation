#include "raylib.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <cmath>

int main() {
    const int screenWidth = 1600;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Gravity simulation!");
    // Allow time for the window to render before starting simulation 
    WaitTime(5.0);
    Vector2 sunPosition = { (float)screenWidth / 2, (float)screenHeight / 2 };
    Vector2 examplePlanetPosition = { (float)screenWidth / 2,(float)screenHeight / 2 };
    int massSun = 5000;
    int massPlanet = 100;
    SetTargetFPS(60);
    // acceleration is 9.8 pixels/s^2 to simulate real gracity (not in use)
    double gravConstant = 6.6743e-11;
    double velocitySunX = 10000;
    double velocitySunY = 10000;
    double velocityPlanetx = 1000;
    double velocityPlanetY = 1000;
    double dx = sunPosition.x - examplePlanetPosition.x;
    double dy = sunPosition.y - examplePlanetPosition.y;
    double r =  std::sqrt(dx * dx + dy * dy);
    double force = (gravConstant * massSun * massPlanet) / (r * r);
    double forceX = force * ((sunPosition.x - examplePlanetPosition.x) / r);
    double forceY = force * ((sunPosition.y - examplePlanetPosition.y) / r);
    auto lastTime = std::chrono::high_resolution_clock::now();
    float angle = 0.0f;

    while (!WindowShouldClose())
    {
        // instead of using steady clock we use high resolution clock so absolute precision is used with deltaframes to avoid choppy motion
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsedTime = currentTime - lastTime;
        float deltaTime = elapsedTime.count();
        lastTime = currentTime;
        if (deltaTime > 0.1f) deltaTime = 0.1f; 
        angle += 2.0f * deltaTime;
        float xRotation = examplePlanetPosition.x +  cosf(angle) * 360;
        float yRotation =examplePlanetPosition.y +  sinf(angle) * 360;
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Physics gravity simulation!", 0, 0, 20, LIGHTGRAY);
        DrawCircleV(examplePlanetPosition, 100, MAROON);
        DrawCircle(xRotation, yRotation,20, GOLD);
        EndDrawing();


        // --- WORKAROUND FOR RAYLIB 6.0 WHITE SCREEN BUG ---
        SwapScreenBuffer(); // Force the GPU to render the frame
        PollInputEvents();  // Force Windows to process window messages
    }

    CloseWindow();
    return 0;
}
/*double calculateDistance(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}*/
