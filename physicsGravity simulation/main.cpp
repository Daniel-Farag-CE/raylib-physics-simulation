#include "raylib.h"
#include <iostream>
#include <chrono>
#include <thread>

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Gravity simulation!");
    // Allow time for the window to render before starting simulation 
    WaitTime(5.0);

    Vector2 sunPosition = { (float)screenWidth / 3, (float)screenWidth / 3 };
    Vector2 examplePlanetPosition = { (float)screenWidth / 2, (float)screenHeight / 2 };

    SetTargetFPS(60);
    // acceleration is 9.8 pixels/s^2 to simulate real gracity
    double acceleration = 9.8;
    double velocity = 0;
    auto lastTime = std::chrono::high_resolution_clock::now();

    while (!WindowShouldClose())
    {
        // instead of using steady clock we use high resolution clock so absolute precision is used with deltaframes to avoid choppy motion
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsedTime = currentTime - lastTime;
        float deltaTime = elapsedTime.count();
        lastTime = currentTime;
        if (deltaTime > 0.1f) deltaTime = 0.1f;

        if (velocity < 200.0f) {
            velocity += acceleration * deltaTime; 
            examplePlanetPosition.y += velocity * deltaTime;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Physics gravity simulation!", 190, 0, 20, LIGHTGRAY);
        DrawCircleV(examplePlanetPosition, 50, MAROON);
        DrawCircleV(sunPosition, 50, RED);
        EndDrawing();


        // --- WORKAROUND FOR RAYLIB 6.0 WHITE SCREEN BUG ---
        SwapScreenBuffer(); // Force the GPU to render the frame
        PollInputEvents();  // Force Windows to process window messages
    }

    CloseWindow();
    return 0;
}
