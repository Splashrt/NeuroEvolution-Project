#ifndef BULLETS_H
#define BULLETS_H

#include "splashkit.h"

struct pea_bullet
{
    int radius = 5;
    int damage = 5;
    color color = COLOR_GREEN;

    float x_coord;
    float y_coord;
    float velocity_x;
    float velocity_y;

    bool active = false;
};

#endif