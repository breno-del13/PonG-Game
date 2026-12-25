#pragma once
#include "IA.hpp"

// Ball properties
struct Pong{
    Vector2 position;
    float radius;
    Color color;
    int velocity;
};

// Paddle properties
struct Paddle{
    Rectangle rectangle;
    int wins;
    int velocity;
    Color color;
};