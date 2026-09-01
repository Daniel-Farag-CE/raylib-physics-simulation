#include "raylib.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <cmath>

int main() {
    const int screenWidth = 1600;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Gravity simulation!");
    // Allow time for the window to render before starting simulation.
    WaitTime(5.0);
    Vector2 sunPosition = { (float)screenWidth / 2, (float)screenHeight / 2 };
    Vector2 planetPosition = { 1100, 400 };
    // Work in progress to add a third planet
    Vector2 marsPosition = { 1200, 600 };
    int massSun = 1000000;
    int massPlanet = 1;
    double gravConstant = 0.5;
    // Via calculations, we determine a Y velocity of 40.8m/s is the required amount for a perfect circular orbit.
    Vector2 planetVelocity = { 0,40.8};
    Vector2 sunVelocity = { 0,5.7 };
    sunVelocity.y = -(massPlanet * planetVelocity.y) / massSun;
    SetTargetFPS(60);
    auto lastTime = std::chrono::high_resolution_clock::now();
    

    while (!WindowShouldClose())
    {
        // instead of using steady clock we use high resolution clock so absolute precision is used with deltaframes to avoid choppy motion
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsedTime = currentTime - lastTime;
        float deltaTime = elapsedTime.count();
        lastTime = currentTime;

        if (deltaTime > 0.1f) deltaTime = 0.1f; 

        // calculate the disatnce of the radius of the planet to the sun/
        double dx = sunPosition.x - planetPosition.x;
        double dy = sunPosition.y - planetPosition.y;
        double r = sqrt(dx * dx + dy * dy);

        // Using F=ma and F=GM1M2/r^2 we can determine acceleration to be a=GM/r^2.
        double acceleration = (gravConstant * massSun)/(r*r);
        double accelerationSun = (gravConstant * massPlanet) / (r * r);
        // Breaking down acceleration into x anx y.
        double accelerationX = acceleration * (dx / r);
        double accelerationY = acceleration * (dy / r);
        double accelerationXSun = accelerationSun * (-dx / r);
        double accelerationYSun = accelerationSun * (-dy / r);
        // Calculate velocity by equation v = v + a*dt.
        planetVelocity.x += accelerationX * deltaTime;
        planetVelocity.y += accelerationY * deltaTime;
        sunVelocity.x += accelerationXSun * deltaTime;
        sunVelocity.y += accelerationYSun * deltaTime;

        // Calculate planet position by equation p = p + v*dt.
        planetPosition.x += planetVelocity.x * deltaTime;
        planetPosition.y += planetVelocity.y * deltaTime;
        sunPosition.x += sunVelocity.x * deltaTime;
        sunPosition.y += sunVelocity.y * deltaTime;
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Physics gravity simulation!", 0, 0, 20, LIGHTGRAY);
        DrawCircleV(sunPosition, 50, GOLD);
        DrawCircle(planetPosition.x,planetPosition.y,20,BLUE);
        DrawCircle(marsPosition.x, marsPosition.y, 20, RED);
        EndDrawing();


        // --- WORKAROUND FOR RAYLIB 6.0 WHITE SCREEN BUG ---
        SwapScreenBuffer(); // Force the GPU to render the frame
        PollInputEvents();  // Force Windows to process window messages
    }

    CloseWindow();
    return 0;
}