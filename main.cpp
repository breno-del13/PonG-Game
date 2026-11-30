
#include "raylib.h"

struct Pong{
    Vector2 position;
    float Raio;
    Color color;
    int velocity;
};

struct Raquet{
    Rectangle rectangle;
    int Victorys;
    int velocity;
    Color color;
};

void ResetBall(Pong &pongBall, float &veloX, float &veloY){
    pongBall.position = {400, 225};
    int lucky = GetRandomValue(0, 1);

    if(lucky == 0){
        veloX = -pongBall.velocity;
    }else{
        veloX = pongBall.velocity;
    }

    veloY = GetRandomValue(-2, 2);

    if(veloY == 0){ veloY = 2.f;}
}

Color Randomcolor(Color paleta[], int &luckyC){
    luckyC = GetRandomValue(0, 12);
    return paleta[luckyC];

}

int main(){

    const int larguradTela = 800;
    const int alturadTela = 450;
    bool Menu = true;
    bool PlayG = false; 
    Rectangle buttonPlay = {290, 200, 250, 30};
    Raquet player1 = {{30, 180, 10, 90}, 0, 4, RAYWHITE}; 
    Raquet player2 = {{760, 180, 10, 90}, 0, 4, RAYWHITE};
    Pong pongBall = {{400, 225}, 20, RAYWHITE, 5};
    pongBall.velocity = 5.0f;
    float veloX= 0;
    float veloY= 0;
    Color paleta[] = {RAYWHITE, RED, GREEN, BLUE, YELLOW, PURPLE, ORANGE, PINK, SKYBLUE, DARKGREEN, DARKBLUE, DARKPURPLE, GOLD};
    Rectangle dimV = {340, 325, 50, 20};
    Rectangle aumV = {430, 325, 50, 20};


    InitWindow(larguradTela, alturadTela, "Pong Game!");
    SetTargetFPS(60);

    int luckyC = GetRandomValue(0, 12);

    ResetBall(pongBall, veloX, veloY);

    while(!WindowShouldClose()){

        if(Menu){
            if(IsKeyPressed(KEY_ENTER) || (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), buttonPlay))){
                Menu = false;
                pongBall.color = Randomcolor(paleta, luckyC);
                player1.color = Randomcolor(paleta, luckyC);
                player2.color = Randomcolor(paleta, luckyC);
                ResetBall(pongBall, veloX, veloY);
            }
            if(CheckCollisionPointRec(GetMousePosition(), dimV) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                pongBall.velocity--;
                if(pongBall.velocity < 1) pongBall.velocity = 1;
            }
            if(CheckCollisionPointRec(GetMousePosition(), aumV) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                pongBall.velocity++;
                
            }
        }else{
            PlayG = true;
        }

        if(PlayG == true){
            
            if(IsKeyDown(KEY_W)){player2.rectangle.y -= player2.velocity;}
            if(IsKeyDown(KEY_S)){player2.rectangle.y += player2.velocity;}
            if(IsKeyDown(KEY_UP)){player1.rectangle.y -= player1.velocity;}
            if(IsKeyDown(KEY_DOWN)){player1.rectangle.y += player1.velocity;}
            pongBall.position.x += veloX;
            pongBall.position.y += veloY;
            


            if(CheckCollisionCircleRec(pongBall.position, pongBall.Raio, player1.rectangle)){
                if(veloX < 0) veloX = -veloX; 
            }

            if(CheckCollisionCircleRec(pongBall.position, pongBall.Raio, player2.rectangle)){
                if(veloX > 0) veloX = -veloX;
            }

            if(pongBall.position.x >= 800){
                Menu = true;
                PlayG = false;
                player1.Victorys++;
                pongBall.position = {400, 225};
                ResetBall(pongBall, veloX, veloY);
            }

            if(pongBall.position.x <= 0){
                Menu = true;
                PlayG = false;
                player2.Victorys++;
                pongBall.position = {400, 225};
                ResetBall(pongBall, veloX, veloY);
            }

            if (pongBall.position.y - pongBall.Raio <= 0 || pongBall.position.y + pongBall.Raio >= alturadTela) {
                veloY = -veloY;
            }
            if(player1.rectangle.y < 0) player1.rectangle.y = 0;
            if(player1.rectangle.y > alturadTela - player1.rectangle.height) player1.rectangle.y = alturadTela - player1.rectangle.height;
            if(player2.rectangle.y < 0) player2.rectangle.y = 0;
            if(player2.rectangle.y > alturadTela - player2.rectangle.height) player2.rectangle.y = alturadTela - player2.rectangle.height;
        }



        BeginDrawing();

        ClearBackground(BLACK);

        if(player1.Victorys >= 1 || player2.Victorys >= 1 ){
            DrawText(TextFormat("PLAYER 1 VICTORY: %d", player1.Victorys), 25, 55, 20, paleta[luckyC]);
            DrawText(TextFormat("PLAYER 2 VICTORY: %d", player2.Victorys), 560, 55, 20, paleta[luckyC]);
        }

        if(Menu){
            
            DrawText("WELCOME TO PONG GAME!!!", 267, 80, 20, paleta[luckyC]);
            DrawRectangleRec(buttonPlay, RAYWHITE);
            DrawText("Press Here to Play", 340, 210, 15, BLACK);
            DrawText("Player 1's controls are the arrow keys, and player 2's are W-S.", 240, 150, 10, paleta[luckyC]); 
            DrawRectangleRec(dimV, RAYWHITE);
            DrawRectangleRec(aumV, RAYWHITE);
            DrawText("+", 457, 325, 20, BLACK);
            DrawText("-", 357, 325, 20, BLACK);
            DrawText(TextFormat("BALL SPEED: %d", pongBall.velocity), 340, 270, 20, paleta[luckyC]);

        }else if(PlayG){
            DrawLine(400, 0, 400, 450, RAYWHITE);
            DrawCircleV(pongBall.position, pongBall.Raio, pongBall.color);
            DrawRectangleRec(player1.rectangle, player1.color);
            DrawRectangleRec(player2.rectangle, player2.color);
        }

        EndDrawing();

    }

    CloseWindow();
    return 0;
}