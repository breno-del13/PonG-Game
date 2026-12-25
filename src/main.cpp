#include "raylib.h"
#include "IA.hpp"
#include "structs.hpp"


void ResetBall(Pong &pongBall, float &velocityX, float &velocityY, int screenWidth, int screenHeight){
    pongBall.position = {screenWidth / 2.0f, screenHeight / 2.0f};
    int randomDirection = GetRandomValue(0, 1);

    // Choose a random horizontal direction
    if(randomDirection == 0){
        velocityX = -pongBall.velocity;
    }else{
        velocityX = pongBall.velocity;
    }

    velocityY = GetRandomValue(-2, 2);

    if(velocityY == 0){ velocityY = 2.f;}
}

Color GetRandomColor(Color palette[], int &randomColorIndex){
    randomColorIndex = GetRandomValue(0, 12);
    return palette[randomColorIndex];

}

int main(){


    bool menu = true;
    bool playGame = false; 
    bool playAI = false;
    Paddle player1 = {{30, 180, 10, 90}, 0, 4, RAYWHITE}; 
    Paddle player2 = {{760, 180, 10, 90}, 0, 4, RAYWHITE};
    Pong pongBall = {{400, 225}, 20, RAYWHITE, 5};
    pongBall.velocity = 5.0f;
    float velocityX= 0;
    float velocityY= 0;
    Color palette[] = {RAYWHITE, RED, GREEN, BLUE, YELLOW, PURPLE, ORANGE, PINK, SKYBLUE, DARKGREEN, DARKBLUE, DARKPURPLE, GOLD};
    int ballTouches = 0;



    InitWindow(800, 450, "Pong Game!");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    InitAudioDevice();
    if(!IsWindowReady()) {
        return 1;
    } 
    SetTargetFPS(60);

    Sound wallSound = LoadSound("Sounds/Tup.wav");
    Sound aiWinSound = LoadSound("Sounds/DIA.wav");
    Sound speedSound = LoadSound("Sounds/Mspeed.mp3");
    Sound touchSound = LoadSound("Sounds/TouchB.mp3");
    Sound winSound = LoadSound("Sounds/Win.mp3");
    Music gameMusic = LoadMusicStream("Sounds/MusicDrm.mp3");

    int randomColorIndex = GetRandomValue(0, 12);
    bool previousFullscreen = false;

    PlayMusicStream(gameMusic);
    SetMusicVolume(gameMusic, 0.5f);

    // Main game loop
    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_F11)) ToggleFullscreen();

        UpdateMusicStream(gameMusic);

        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        float centerX = screenWidth / 2.0f;
        float positionY = screenHeight * 0.70f;

        // Keep paddles at a fixed distance from the screen edges
        player1.rectangle.x = 30;
        player2.rectangle.x = screenWidth - player2.rectangle.width - 30;


        Rectangle decreaseSpeed = {centerX + 10, positionY, 50, 25};
        Rectangle increaseSpeed = {centerX - 60, positionY, 50, 25};

        Rectangle playButton = 
        {(screenWidth - 250) / 2.0f,
        screenHeight * 0.37f,
        250,
        35};

        Rectangle aiButton = 
        {(screenWidth - 250) / 2.0f,
        screenHeight * 0.50f,
        250,
        35};

        const char *title = "WELCOME TO PONG GAME!!!";
        int titleWidth = MeasureText(title, 30);
        const char* controls = "Player 1's controls are the arrow keys, and player 2's are W-S.";
        int controlsWidth = MeasureText(controls, 15);
        const char* playText = "Press Here to Play: 1V1";
        const char* aiText = "Press Here to Play with AI";
        int textWidth = MeasureText(playText, 15);
        int textHeight = 15;




        // Menu input
        if(menu){


            if((IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), playButton))){
                menu = false;
                playGame = true;
                pongBall.color = GetRandomColor(palette, randomColorIndex);
                player1.color = GetRandomColor(palette, randomColorIndex);
                player2.color = GetRandomColor(palette, randomColorIndex);
                ResetBall(pongBall, velocityX, velocityY, screenWidth, screenHeight);
            }

            if((IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), aiButton))){
                menu = false;
                playAI = true;
                pongBall.color = GetRandomColor(palette, randomColorIndex);
                player1.color = GetRandomColor(palette, randomColorIndex);
                player2.color = GetRandomColor(palette, randomColorIndex);
                ResetBall(pongBall, velocityX, velocityY, screenWidth, screenHeight);

            }

            // Adjust the starting ball speed
            if(CheckCollisionPointRec(GetMousePosition(), decreaseSpeed) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                pongBall.velocity--;
                if(pongBall.velocity < 1) pongBall.velocity = 1;
            }
            if(CheckCollisionPointRec(GetMousePosition(), increaseSpeed) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                pongBall.velocity++;

            }
        }
        if(playAI || playGame){

            // Player and AI movement
            if(IsKeyDown(KEY_UP)){player1.rectangle.y -= player1.velocity;}
            if(IsKeyDown(KEY_DOWN)){player1.rectangle.y += player1.velocity;}
            if(playAI){
                UpdateAI(pongBall, player2);
            }
            else{
                if(IsKeyDown(KEY_W)){player2.rectangle.y -= player2.velocity;}
                if(IsKeyDown(KEY_S)){player2.rectangle.y += player2.velocity;}
            }


            // Update ball position
            pongBall.position.x += velocityX;
            pongBall.position.y += velocityY;

            // Apply the fullscreen speed adjustment once per transition
            if(IsWindowFullscreen() && !previousFullscreen){
                velocityX *= 1.0007f;
                velocityY *= 1.0007f;
            }

            previousFullscreen = IsWindowFullscreen();


            // Paddle collisions
            if(CheckCollisionCircleRec(pongBall.position, pongBall.radius, player1.rectangle)){
                if(velocityX < 0) velocityX = -velocityX; 
                ballTouches++;
                PlaySound(touchSound);

                // Increase speed every three touches
                if(ballTouches % 3 == 0){
                    velocityX *= 1.0005f;
                    velocityY *= 1.0005f;
                    PlaySound(speedSound);
                }
            }

            if(CheckCollisionCircleRec(pongBall.position, pongBall.radius, player2.rectangle)){
                if(velocityX > 0) velocityX = -velocityX;
                ballTouches++;
                PlaySound(touchSound);

                // Increase speed every three touches
                if(ballTouches % 3 == 0){
                    velocityX *= 1.0005f;
                    velocityY *= 1.0005f;
                    PlaySound(speedSound);
                }
            }

            // Player 1 scores
            if(pongBall.position.x >= screenWidth){
                menu = true;
                playGame = false;
                playAI = false;
                player1.wins++;
                pongBall.velocity = 5;
                ResetBall(pongBall, velocityX, velocityY, screenWidth, screenHeight);
                ballTouches = 0;
                PlaySound(winSound);
                PauseMusicStream(gameMusic);

            }

            // Player 2 scores
            if(pongBall.position.x <= 0){
                menu = true;
                playGame = false;

                if(playAI){
                    PlaySound(aiWinSound);
                }else{
                    PlaySound(winSound);
                }

                playAI = false;
                player2.wins++;
                pongBall.velocity = 5;
                ResetBall(pongBall, velocityX, velocityY, screenWidth, screenHeight);
                ballTouches = 0;
                PauseMusicStream(gameMusic);

            }

            // Bounce off the top and bottom walls
            if (pongBall.position.y - pongBall.radius <= 0 || pongBall.position.y + pongBall.radius >= screenHeight) {
                velocityY = -velocityY;
                PlaySound(wallSound);


            }

            // Keep paddles inside the screen
            if(player1.rectangle.y < 0) player1.rectangle.y = 0;
            if(player1.rectangle.y > screenHeight - player1.rectangle.height) player1.rectangle.y = screenHeight - player1.rectangle.height;
            if(player2.rectangle.y < 0) player2.rectangle.y = 0;
            if(player2.rectangle.y > screenHeight - player2.rectangle.height) player2.rectangle.y = screenHeight - player2.rectangle.height;
        }



        BeginDrawing();

        ClearBackground(BLACK);

        // Draw the current score
        if(player1.wins >= 1 || player2.wins >= 1 ){
            DrawText(TextFormat("PLAYER 1 VICTORY: %d", player1.wins), screenWidth * 0.040f, screenHeight * 0.45f, 20, palette[randomColorIndex]);
            DrawText(TextFormat("PLAYER 2 VICTORY: %d", player2.wins), screenWidth * 0.70f, screenHeight * 0.45f, 20, palette[randomColorIndex]);
        }

        // Menu rendering
        if(menu){

            DrawText(title, (screenWidth - titleWidth) / 2, screenHeight / 10, 30, palette[randomColorIndex]);
            DrawRectangleRec(playButton, RAYWHITE);
            DrawRectangleRec(aiButton, RAYWHITE);
            DrawText(aiText, aiButton.x + (aiButton.width - textWidth) / 2, aiButton.y + (aiButton.height - textHeight) / 2, 15, BLACK);
            DrawText(playText, playButton.x + (playButton.width - textWidth) / 2, playButton.y + (playButton.height - textHeight) / 2, 15, BLACK);
            DrawText(controls, (screenWidth - controlsWidth) / 2, screenHeight / 3.7, 15, palette[randomColorIndex]);
            DrawRectangleRec(decreaseSpeed, RAYWHITE);
            DrawRectangleRec(increaseSpeed, RAYWHITE);
            DrawText("+", increaseSpeed.x + 20, increaseSpeed.y, 20, BLACK);
            DrawText("-", decreaseSpeed.x + 20, decreaseSpeed.y, 20, BLACK);
            DrawText(TextFormat("BALL SPEED: %d", pongBall.velocity), increaseSpeed.x - 5, decreaseSpeed.y - 25, 20, palette[randomColorIndex]);

        }else if(playGame || playAI){
            // Game rendering
            DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, GOLD);
            DrawCircleV(pongBall.position, pongBall.radius, pongBall.color);
            DrawRectangleRec(player1.rectangle, player1.color);
            DrawRectangleRec(player2.rectangle, player2.color);
        }

        EndDrawing();

    }

    // Release audio resources
    UnloadSound(wallSound);
    UnloadSound(aiWinSound);
    UnloadSound(touchSound);
    UnloadSound(speedSound);
    UnloadSound(winSound);
    UnloadMusicStream(gameMusic);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}