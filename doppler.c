/*
    To Run:
        gcc doppler.c -o doppler -lraylib
        ./doppler

*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/param.h>
#include <raylib.h>

float waveRadiusIncrease = 5.0;
Vector2 circlePoint = {5.0,5.0};
float circleRadius  = 5.0; 
int waveCount = 500;
int width   = 800;
int height  = 450;

int currentWaves = 0;
int waveIndex = 0;

typedef struct wave {
    Vector2 wavePoint;
    int radius;
} wave;

void addWave(wave* waveArray)
{
    if(waveIndex == waveCount) waveIndex = 0;
    int wIndex = waveIndex;
    ++currentWaves;
    currentWaves = MIN(waveCount, currentWaves);
    wave w = {circlePoint, circleRadius};
    waveArray[wIndex] = w;
    ++waveIndex;
}

void drawWaves(wave* waveArray)
{

    for(int i = 0 ; i < currentWaves; ++i)
    {
        wave w = waveArray[i];
        DrawCircleLinesV(w.wavePoint, w.radius, RED);
    }
}

void updateWaves(wave* waveArray)
{
    for(int i = 0 ; i < currentWaves; ++i)
    {
        waveArray[i].radius += waveRadiusIncrease;
    }

}

int main(int argc, char * argv[])
{
    wave* waveArray = (wave*)malloc(waveCount * sizeof(wave));
    ++currentWaves;
   
    InitWindow(width, height, "Bleh");
    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        // Update
        circlePoint = GetMousePosition();

        addWave(waveArray);
        
        updateWaves(waveArray);

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            DrawCircleV(circlePoint, circleRadius, WHITE);
            drawWaves(waveArray);
        EndDrawing();
    }

    // DeInit
    CloseWindow();
    free(waveArray);
    return 0;
}