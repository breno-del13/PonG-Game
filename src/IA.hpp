#pragma once
#include "raylib.h"
#include "structs.hpp"



void UpdateAI(const Pong &ball, Paddle &ai){
    float targetY= ball.position.y;
    float &positionAI = ai.rectangle.y;

    float velocity = 4;
    float margin = 10;

    // Track the ball within a vertical dead zone
    if(positionAI > targetY + margin){
        positionAI -= velocity;
    }else if(positionAI < targetY - margin){
        positionAI += velocity;
    }

}