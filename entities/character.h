#ifndef GUNS_H
#define GUNS_H

#include "splashkit-arrays.h"
#include "bullets.h"

struct Gun
{
    int ammo_left;
    int magazine_size;
    float bullet_speed;

    int reload_delay;
    int reload_delay_headless;

    bool reloading;
    float reload_start;

    int gun_delay;

    int frames_remaining;
};

// inheritance struct
struct pea_shooter : Gun
{
    fixed_array<pea_bullet, 10> magazine;

    // constructor for peashooter
    pea_shooter()
    {
        ammo_left = 10;
        magazine_size = 10;
        bullet_speed = 10;
        reload_delay = 2000;
        gun_delay = 10;

        reload_delay_headless = 120;
    }
};

#endif
