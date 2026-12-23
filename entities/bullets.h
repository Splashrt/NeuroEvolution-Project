#ifndef CHARACTER_H
#define CHARACTER_H

#include "splashkit.h"
#include "splashkit-arrays.h"
#include "guns.h"
#include "../system/AI/neural_network.h"

struct Character
{
    int radius = 20;
    int speed = 5;
    float health = 100;

    float x_coord = 0;
    float y_coord = 0;
    float velocity_x = 0;
    float velocity_y = 0;

    float reward = 0;
    float last_frame_reward = 0;
    float frame_reward = 0;

    float closest_bullet_x = 0;
    float closest_bullet_y = 0;
    float closest_bullet_distance = 1000;

    float closest_bullet_velocity_x = 0;
    float closest_bullet_velocity_y = 0;

    float damage_taken_frame = 0;
    float damage_dealt_frame = 0;

    int damage_dealt = 0;
    int damage_taken = 0;
    int kills = 0;

    bool death = false;
};

struct player : Character
{
    color color = COLOR_BLACK;
    pea_shooter guntype;
    string mode = "normal";

    player()
    {
        radius = 20;
        speed = 5;
        x_coord = 700;
        y_coord = 300;
    }
};

struct AI_one : Character
{
    color color = COLOR_RED;
    pea_shooter guntype;
    NN model;
    string mode = "training";

    float last_velocity_x = 0;
    float last_velocity_y = 0;
    int last_action = 0;
    bool shooting = false;
    int attempt_boundry = 0;

    AI_one()
    {
        radius = 15;
        speed = 5;
        x_coord = 700;
        y_coord = 300;
    }
};

struct AI_two : Character
{
    color color = COLOR_PINK;
    pea_shooter guntype;
    NN model;
    string mode = "training";

    float last_velocity_x = 0;
    float last_velocity_y = 0;
    int last_action = 0;
    bool shooting = false;
    int attempt_boundry = 0;

    AI_two()
    {
        radius = 15;
        speed = 5;
        x_coord = 100;
        y_coord = 300;
    }
};

struct AI_final : Character
{
    color color = COLOR_PINK;
    pea_shooter guntype;
    NN model;
    string mode = "normal";

    float last_velocity_x = 0;
    float last_velocity_y = 0;
    int last_action = 0;
    bool shooting = false;
    int attempt_boundry = 0;

    AI_final()
    {
        radius = 15;
        speed = 5;
        x_coord = 100;
        y_coord = 300;
    }
};

struct Population : Character
{
    pea_shooter guntype;
    NN model;
    string mode = "training";

    float last_velocity_x = 0;
    float last_velocity_y = 0;
    int last_action = 0;

    fixed_array<AI_one, 32> pop1;
    fixed_array<AI_two, 32> pop2;
};

#endif