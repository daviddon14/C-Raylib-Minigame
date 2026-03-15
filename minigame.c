#include "raylib.h"
#include <math.h> 

int main() {
    InitWindow(900, 500, "Oblock Slots");
    InitAudioDevice();
    SetTargetFPS(60);

    Texture2D poze[5];
    poze[0] = LoadTexture("noFilter.png");
    poze[1] = LoadTexture("block.png");
    poze[2] = LoadTexture("glock.png");
    poze[3] = LoadTexture("mural.png");
    poze[4] = LoadTexture("durk-768.png");

    Music bgMusic = LoadMusicStream("thtto.mp3");
    bgMusic.looping = true;
    SetMusicVolume(bgMusic, 0.5f);
    PlayMusicStream(bgMusic);

    int displayRol[5] = { 0, 1, 2, 3, 4 }; 
    int finalRol[5] = { 0, 0, 0, 0, 0 };   
    const char* mesaj = "";

    bool isSpinning = false;
    float spinTimer = 0.0f;
    float stopTimes[5] = { 0.5f, 1.0f, 1.5f, 2.0f, 2.5f }; 
    float offsetY[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };   
    float spinSpeed = 1400.0f; 

    float maxSlotWidth = 140.0f;
    float maxSlotHeight = 200.0f;
    float startX = 60.0f;
    float spacing = 160.0f;

    while (!WindowShouldClose())
    {
        UpdateMusicStream(bgMusic);

       
        if (IsKeyPressed(KEY_SPACE) && !isSpinning) {
            isSpinning = true;
            spinTimer = 0.0f;
            mesaj = "";

            for (int i = 0; i < 5; i++) {
                finalRol[i] = GetRandomValue(0, 4); 
                offsetY[i] = 0.0f;
            }
        }

       
        if (isSpinning) {
            spinTimer += GetFrameTime();
            bool allStopped = true;

            for (int i = 0; i < 5; i++) {
                
                if (spinTimer < stopTimes[i]) {
                    allStopped = false;
                    offsetY[i] += spinSpeed * GetFrameTime(); 

                    
                    if (offsetY[i] > maxSlotHeight) {
                        offsetY[i] -= maxSlotHeight;
                        displayRol[i] = GetRandomValue(0, 4); 
                    }
                }
                else {
                    
                    offsetY[i] = 0.0f;
                    displayRol[i] = finalRol[i];
                }
            }

            
            if (allStopped) {
                isSpinning = false;
                if (finalRol[0] == finalRol[1] && finalRol[1] == finalRol[2] &&
                    finalRol[2] == finalRol[3] && finalRol[3] == finalRol[4]) {
                    mesaj = "WE SLIDIN!!!";
                }
            }
        }

        
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("PRESS SPACE TO SLIDE 4 VON #LLKV", 220, 40, 20, RED);

        for (int i = 0; i < 5; i++) {
            float rectX = startX + (i * spacing);
            float rectY = 130.0f;

           
            BeginScissorMode((int)rectX, (int)rectY, (int)maxSlotWidth, (int)maxSlotHeight);

           
            Texture2D tex1 = poze[displayRol[i]];
            float scale1 = fminf(maxSlotWidth / tex1.width, maxSlotHeight / tex1.height);
            float posX1 = rectX + ((maxSlotWidth - (tex1.width * scale1)) / 2.0f);
            float posY1 = rectY + ((maxSlotHeight - (tex1.height * scale1)) / 2.0f);
            DrawTextureEx(tex1, (Vector2) { posX1, posY1 + offsetY[i] }, 0.0f, scale1, WHITE);

           
            if (offsetY[i] > 0.0f) {
                Texture2D tex2 = poze[(displayRol[i] + 1) % 5];
                float scale2 = fminf(maxSlotWidth / tex2.width, maxSlotHeight / tex2.height);
                float posX2 = rectX + ((maxSlotWidth - (tex2.width * scale2)) / 2.0f);
                float posY2 = rectY + ((maxSlotHeight - (tex2.height * scale2)) / 2.0f);
                DrawTextureEx(tex2, (Vector2) { posX2, posY2 + offsetY[i] - maxSlotHeight }, 0.0f, scale2, WHITE);
            }

            EndScissorMode(); 

            
            DrawRectangleLines((int)rectX, (int)rectY, (int)maxSlotWidth, (int)maxSlotHeight, LIGHTGRAY);
        }

        DrawText(mesaj, 330, 400, 40, GREEN);

        EndDrawing();
    }

    for (int i = 0; i < 5; i++) {
        UnloadTexture(poze[i]);
    }
    UnloadMusicStream(bgMusic);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}